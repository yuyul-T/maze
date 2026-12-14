#include "player.h"
#include "raymath.h"
#include"shield.h"

const float PLAYER_FRAME_TIME{0.1F};

Player::Player(Maze& m,ShieldSystem& s): maze(&m),shield(&s){
    Image player_image {LoadImage("../assets/character.png")};
    texture = LoadTextureFromImage(player_image);
    UnloadImage(player_image);

    //起点初始化，将当前坐标，像素坐标，目标位置都设置为起点
    auto start_coord = m.get_start_coord();
    curr_coor = start_coord;//将玩家当前坐标赋值成起点坐标
    position = m.get_tile_position(start_coord);
    target_position=position;
}

Player::~Player(){
    // 将角色贴图从显存中删除
    UnloadTexture(texture);
}

//角色更新主函数，每帧调用1次
//先更新受伤和无敌的倒计时
//检测键盘输入，处理移动指令，如果玩家没有在移动，直接结束，如果正在移动，更新走路动画移动角色位置
void Player::update(){
    //递减受击/无敌计时器
    if(hurtTimer>0.0f)   hurtTimer-=GetFrameTime();
    if(invulnTimer>0.0f)  invulnTimer-=GetFrameTime();

    control_update();//输入控制
    if(state==STANDING) {return;}
    determine_frame_rectangle();//更新当前动画帧
    walk_update();//沿目标位置移动
}

//计算角色当前动画帧，循环播放走路动画，每0.1秒切换一张行走图片
void Player::determine_frame_rectangle(){
    timer += GetFrameTime();
    if(timer>=PLAYER_FRAME_TIME){
        timer = 0;
        ++curr_frame;
        if(curr_frame>2){
            curr_frame = 0;
        }
    }
    curr_frame_rectangle.x = curr_frame * 48.0f;
}

//在屏幕上绘制角色
void Player::draw() const {
    //无敌帧内闪烁，即无敌时间放大后为偶数时不画玩家，产生无敌状态时一帧画一帧不画的情况
    if(invulnTimer>0.0f && static_cast<int>(invulnTimer*12)%2==0){
        return;
    }

    //受击时叠红色调，否则正常白色
    Color tint=hurtTimer>0.0f ? Color{255,80,80,220}:WHITE;

    DrawTextureRec(texture,curr_frame_rectangle,{position.x+8.0f,position.y+8.0f},tint);
}

//转向 参数to_state：更改的方向
void Player::turn(const PlayerState to_state){
    if (state == to_state){return;}

    state = to_state;
    curr_frame = 0;//动画帧编号重置为0，从这一行的第一张走路帧开始播放
    curr_frame_rectangle.x = 0;
    curr_frame_rectangle.y = static_cast<int>(to_state) * 48.0F;
    timer = 0.0F;//走路动画重新计时
}

//移动更新函数，每帧调用一次
void Player::walk_update(){
   if(state==STANDING)
   {
        return;
   }
    
    Vector2 delta=Vector2Subtract(target_position,position);//记录玩家从当前位置指向目标位置的偏移量
    float distance = Vector2Length(delta);//计算向量直线距离

    //实际速度=基础速度×地块系数（草地1/3）x药水倍率（加速 2）
    float step=speed * terrain.get_speed_scale() *speed_multiplier * GetFrameTime();

    if(distance<=step||distance<=0.5f)
    {
        position=target_position;
        state=STANDING;
        return;
    }//判断剩下的距离和本帧能走的距离

    //将玩家往目标更靠近一点，更新玩家当前位置
    Vector2 direction=Vector2Normalize(delta);
    position = Vector2Add(position,Vector2Scale(direction,step));
}

//控制更新函数，每帧调用一次
void Player::control_update()
{
    if (maze == nullptr)
    {
        return;
    }

    PlayerState pressedDir = STANDING;

    if (IsKeyDown(KEY_UP))  pressedDir = UP;
    if (IsKeyDown(KEY_DOWN))  pressedDir = DOWN;
    if (IsKeyDown(KEY_LEFT))  pressedDir = LEFT;
    if (IsKeyDown(KEY_RIGHT)) pressedDir = RIGHT;
    
    //移动中判断，不接收下一格的输入
    if(state!=STANDING)
    {
        return;
    }

    //松手后直接返回什么都不做
    if(pressedDir==STANDING){
        return;
    }

    //查找目标坐标
    Coordinate target_coor{curr_coor};
    if (pressedDir == DOWN)  target_coor.y += 1;
    if (pressedDir == LEFT)  target_coor.x -= 1;
    if (pressedDir == RIGHT) target_coor.x += 1;
    if (pressedDir == UP)    target_coor.y -= 1;

    //边界检查
    if (target_coor.x < 0 || target_coor.x >= maze->get_width() ||
        target_coor.y < 0 || target_coor.y >= maze->get_height())
    {   return;}

    //查询下一个地块
    TileType nextTile = maze->get_tile_type(target_coor);

    //可通行判断，墙不能走
    if (!TerrainEffect::can_player_enter(nextTile))
    {
        return;
    }

    //转向，更新朝向和动画
    turn(pressedDir);

    //设置目标和当前坐标
    target_position = maze->get_tile_position(target_coor);
    curr_coor = target_coor;

    //进入新格子：草地减速、熔岩计数、拾取护盾
    on_enter_tile();
}

//回到起点并清楚玩家状态
void Player::reset(Maze& newMaze)
{
    maze = &newMaze;

    Coordinate start=newMaze.get_start_coord();
    curr_coor=start;
    position=newMaze.get_tile_position(start);
    target_position=position;

    state=STANDING;
    curr_frame=0;
    timer=0.0f;

    speed_multiplier=1.0f; // 重开游戏时清掉药水加速

    // 重置高级状态
    terrain.reset();
    shield->clear();
    hurtTimer=0.0F;
    invulnTimer=0.0F;
}

// 进入新格子时触发地块效果
void Player::on_enter_tile() {
    TileType type = maze->get_tile_type(curr_coor);

    TerrainEnterResult result = terrain.on_enter(
        type,
        *shield,
        invulnTimer > 0.0F
    );

    //如果收到伤害就更新状态
    if(result.lava_damage){
        hurtTimer = 0.35F;
        invulnTimer = 0.8F;
    }
}
