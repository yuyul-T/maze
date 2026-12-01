#include "player.h"
#include "raymath.h"
#include <cmath>

const float PLAYER_FRAME_TIME{0.1F};

Player::Player(Maze& m): maze(m){
    Image player_image {LoadImage("../assets/character.png")};
    texture = LoadTextureFromImage(player_image);
    UnloadImage(player_image);

    Coordinate start_coord = m.get_start_coord();
    curr_coor = start_coord;
    position = m.get_tile_position(start_coord);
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
    if(state == STANDING) {return;}

    //监测是否已经到达目标点
    if(float epsilon{0.001F}; // 浮点数不能直接判断等于，需要使用误差判断
            std::fabs(target_position.x - position.x) <= epsilon
            && std::fabs(target_position.y - position.y) <= epsilon){
        state = STANDING;
        return;
    }

    //根据目标和当前位置计算速度向量
    auto direction {Vector2Subtract(target_position, position)};
    direction = Vector2Normalize(direction);
    auto velocity = Vector2Scale(direction, speed*speedScale*GetFrameTime());

    // 更新当前位置
    position = Vector2Add(position, velocity);
}

//控制更新函数，每帧调用一次
void Player::control_update(){
    if(state != STANDING) {return;}

    Coordinate target_coor{curr_coor};
    
    // 检测是否按下方向键
    if(IsKeyDown(KEY_DOWN)){
        if(state != DOWN){turn(DOWN);}
        ++target_coor.y;
    }else if(IsKeyDown(KEY_LEFT)){
        if(state != LEFT){turn(LEFT);}
        --target_coor.x;
    }else if(IsKeyDown(KEY_RIGHT)){
        if(state != RIGHT){turn(RIGHT);}
        ++target_coor.x;
    }else if(IsKeyDown(KEY_UP)){
        if(state != UP){turn(UP);}
        --target_coor.y;
    }else{
        return;
    }

    if(maze.get_tile_type(target_coor) == WALL){return;}

    //更新目标位置和当前位置
    target_position = maze.get_tile_position(target_coor);
    curr_coor = target_coor;

    //进入新格子：草地减速、熔岩计数、拾取护盾
    on_enter_tile();
}

// 进入新格子时触发地块效果
void Player::on_enter_tile(){
    TileType type = maze.get_tile_type(curr_coor);

    // 草地：速度降到原速度 1/3；其余地面恢复原速
    speedScale = (type == GRASS) ? (1.0f / 3.0f) : 1.0f;

    // 重复踩同一个格子（来回踱步）不重复触发拾取/熔岩计数
    if(type == lastTile){ return; }
    lastTile = type;

    // 拾取护盾：获得 2 层护盾，道具格变为普通地面（消失，不重复拾取）
    if(type == SHIELD){
        shieldHp = 2;
        maze.set_tile_type(curr_coor, FLOOR);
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