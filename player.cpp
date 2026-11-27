#include "player.h"
#include "raymath.h"
#include <cmath>

const float PLAYER_FRAME_TIME{0.1F};

Player::Player(const Maze& m): maze(m){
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
    DrawTextureRec(texture, curr_frame_rectangle, {position.x+8.0f,position.y+8.0f}, WHITE);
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
    if(float epsilon{0.5F}; // 浮点数不能直接判断等于，需要使用误差判断
            std::fabs(target_position.x - position.x) <= epsilon
            && std::fabs(target_position.y - position.y) <= epsilon){
        state = STANDING;
        return;
    }

    //根据目标和当前位置计算速度向量
    auto direction {Vector2Subtract(target_position, position)};
    direction = Vector2Normalize(direction);
    auto velocity = Vector2Scale(direction, speed*GetFrameTime());

    // 更新当前位置
    position = Vector2Add(position, velocity);
}

//控制更新函数，每帧调用一次
void Player::control_update(){
    // 每一帧都读按键，不管走没走，持续刷新缓存
    PlayerState pressedDir = STANDING;
    if(IsKeyDown(KEY_DOWN)) pressedDir = DOWN;
    if(IsKeyDown(KEY_LEFT)) pressedDir = LEFT;
    if(IsKeyDown(KEY_RIGHT)) pressedDir = RIGHT;
    if(IsKeyDown(KEY_UP)) pressedDir = UP;

    if(pressedDir != STANDING)
    {
        bufferedDir = pressedDir;
    }
    else{
        bufferedDir=STANDING;
    }

    // 正在走路，只更新缓存，不发起新移动
    if(state != STANDING)
    {
        return;
    }

    // 现在静止，读取缓存里的方向
    if(bufferedDir == STANDING)
    {
        return;
    }

    Coordinate target_coor{curr_coor};
    if(bufferedDir == DOWN) target_coor.y += 1;
    if(bufferedDir == LEFT) target_coor.x -= 1;
    if(bufferedDir == RIGHT) target_coor.x += 1;
    if(bufferedDir == UP) target_coor.y -= 1;

    if(target_coor.x<0||target_coor.x>=20||target_coor.y<0||target_coor.y>=20)
    {
        return;
    }

    TileType nextTile=maze.get_tile_type(target_coor);
    if(nextTile == WALL||nextTile == LAVA)
    {
        return;
    }

    turn(bufferedDir);
    target_position = maze.get_tile_position(target_coor);
    curr_coor = target_coor;
}

void Player::reset(const Maze& m)
{
    Coordinate start=m.get_start_coord();
    curr_coor=start;
    position=m.get_tile_position(start);
    target_position=position;
    state=STANDING;
    curr_frame=0;
    timer=0.0f;
}
