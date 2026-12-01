#include "player.h"
#include "raymath.h"
#include <cmath>

const float PLAYER_FRAME_TIME{0.1F};

Player::Player(Maze& m): maze(&m){
    Image player_image {LoadImage("../assets/character.png")};
    texture = LoadTextureFromImage(player_image);
    UnloadImage(player_image);

    Coordinate start_coord = m.get_start_coord();
    curr_coor = start_coord;
    position = m.get_tile_position(start_coord);
    target_position=position;
}

Player::~Player(){
    // 将角色贴图从显存中删除
    UnloadTexture(texture);
}

//角色更新主函数，每帧调用1次
void Player::update(){
    // 递减受击/无敌计时器
    if(hurtTimer > 0.0f)  hurtTimer  -= GetFrameTime();
    if(invulnTimer > 0.0f) invulnTimer -= GetFrameTime();

    control_update();
    if (state == STANDING) {return;}
    determine_frame_rectangle();
    walk_update();
}

// 计算角色当前动画帧
void Player::determine_frame_rectangle(){
    timer += GetFrameTime();
    if(timer >= PLAYER_FRAME_TIME){
        timer = 0;
        ++curr_frame;
        if(curr_frame > 2){curr_frame = 0;}
    }
    curr_frame_rectangle.x = curr_frame * 48.0f;
}

//在屏幕上绘制角色
void Player::draw() const {
    // 无敌帧内闪烁：间隔显隐，避免连续受击看不出来
    if(invulnTimer > 0.0f && static_cast<int>(invulnTimer * 12) % 2 == 0){
        return;
    }
    // 受击时叠红色调；否则正常白色
    Color tint = hurtTimer > 0.0f ? Color{255, 80, 80, 220} : WHITE;
    DrawTextureRec(texture, curr_frame_rectangle, {position.x+8.0f,position.y+8.0f}, tint);
}

//转向  参数to_state：更改的方向
void Player::turn(const PlayerState to_state){
    if (state == to_state){return;}

    state = to_state;
    curr_frame = 0;
    curr_frame_rectangle.x = 0;
    curr_frame_rectangle.y = static_cast<int>(to_state) * 48.0F;
    timer = 0.0F;
}

//移动更新函数，每帧调用一次
void Player::walk_update(){
   if(state==STANDING)
   {
        return;
   }
    
    Vector2 delta=Vector2Subtract(target_position,position);
    float distance = Vector2Length(delta);
    float step=speed*GetFrameTime();

    if(distance<=step||distance<=0.5f)
    {
        position=target_position;
        state=STANDING;
        return;
    }

    Vector2 direction=Vector2Normalize(delta);
    position = Vector2Add(position,Vector2Scale(direction,step*speedScale));
}

//控制更新函数，每帧调用一次
void Player::control_update()
{
    if (maze == nullptr)
    {
        return;
    }

    PlayerState pressedDir = STANDING;
    if (IsKeyDown(KEY_UP))    pressedDir = UP;
    if (IsKeyDown(KEY_DOWN))  pressedDir = DOWN;
    if (IsKeyDown(KEY_LEFT))  pressedDir = LEFT;
    if (IsKeyDown(KEY_RIGHT)) pressedDir = RIGHT;

    // 正在移动到当前格子中心，先不处理下一次移动
    if (state != STANDING)
    {
        return;
    }

    // 松手后不保留上一次方向
    if (pressedDir == STANDING)
    {
        return;
    }

    Coordinate target_coor{curr_coor};

    if (pressedDir == DOWN)  target_coor.y += 1;
    if (pressedDir == LEFT)  target_coor.x -= 1;
    if (pressedDir == RIGHT) target_coor.x += 1;
    if (pressedDir == UP)    target_coor.y -= 1;

    if (target_coor.x < 0 || target_coor.x >= maze->get_width() ||
        target_coor.y < 0 || target_coor.y >= maze->get_height())
    {
        return;
    }

    TileType nextTile = maze->get_tile_type(target_coor);

    // 只有墙不能走，岩浆和草地都能走
    if (nextTile == WALL)
    {
        return;
    }

    turn(pressedDir);
    target_position = maze->get_tile_position(target_coor);
    curr_coor = target_coor;

    //进入新格子：草地减速、熔岩计数、拾取护盾
    on_enter_tile();
}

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

    // 重置高级状态
    speedScale=1.0f;
    shieldHp=0;
    lavaCount=0;
    hurtTimer=0.0f;
    invulnTimer=0.0f;
    lastTile=FLOOR;
}

// 进入新格子时触发地块效果
void Player::on_enter_tile(){
    TileType type = maze->get_tile_type(curr_coor);

    // 草地：速度降到原速度 1/3；其余地面恢复原速
    speedScale = (type == GRASS) ? (1.0f / 3.0f) : 1.0f;

    // 重复踩同一个格子（来回踱步）不重复触发拾取/熔岩计数
    if(type == lastTile){ return; }
    lastTile = type;

    // 拾取护盾：获得 2 层护盾，道具格变为普通地面（消失，不重复拾取）
    if(type == SHIELD){
        if(shieldHp<5)
            shieldHp++;
        maze->set_tile_type(curr_coor, FLOOR);
    }

    // 熔岩：有护盾则抵扣一次（消耗一层护盾），否则计入踩熔岩次数
    if(type == LAVA){
        if(invulnTimer > 0.0f) return; // 无敌帧内不重复结算
        if(shieldHp > 0){
            --shieldHp;
        }else{
            ++lavaCount;
        }
        hurtTimer = 0.35f;   // 受击闪红
        invulnTimer = 0.8f;  // 无敌帧
    }
}
