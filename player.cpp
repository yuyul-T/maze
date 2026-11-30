#include "player.h"
#include "raymath.h"
#include <cmath>

const float PLAYER_FRAME_TIME{0.1F};

Player::Player(const Maze& m): maze(&m){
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
   if(state==STANDING)
   {
        return;
   }
    
    Vector2 delta=Vector2Subtract(target_position,position);
    float distance = Vector2Length(delta);
    float step=speed*speed_multiplier*GetFrameTime();

    if(distance<=step||distance<=0.5f)
    {
        position=target_position;
        state=STANDING;
        return;
    }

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
}

void Player::reset(const Maze& newMaze)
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
}
