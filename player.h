//定义角色相关的信息
#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "maze.h"

// 当前角色的状态
enum PlayerState{
    STANDING = -1,DOWN, LEFT, RIGHT, UP 
};

struct Player{
private:
    Texture2D texture; // 角色的贴图
    Vector2 position; // 角色当前在屏幕上的位置（像素坐标）
    PlayerState state{STANDING};//初始状态，静止
    Rectangle curr_frame_rectangle{0,0, 48.0F, 48.0F}; // 关键帧矩形，用于标注贴图中渲染的区域
    int curr_frame{0}; // 当前关键帧
    float timer{0.0F}; // 计时器，用于计算关键帧动画
    Coordinate curr_coor; // 当前坐标（地图坐标）
    TileType lastTile{FLOOR}; // 上一次所在格子，用于判断是否重复踩同一格
    Vector2 target_position; // 目标位置，角色需要移动到的位置
    float speed{80}; // 基础移动速度（像素/秒）
    Maze* maze=nullptr; // 迷宫对象，用于获取地块类型以及其在屏幕上的像素位置

    // —— 高级地块 / 护盾 / 受击状态 ——
    float speedScale{1.0f}; // 速度系数：草地为 1/3，其余为 1
    float speed_multiplier{1.0F}; // 速度倍率：加速药水为 2，平时为 1
    int   shieldHp{0}; // 护盾层数，0 = 无护盾
    int   lavaCount{0}; // 已踩熔岩次数（第 2 次失败）
    float hurtTimer{0.0f}; // 受击闪红剩余时间
    float invulnTimer{0.0f}; // 无敌帧剩余时间，防连续掉血

    void determine_frame_rectangle(); //计算当前应显示的关键帧
    void turn(PlayerState); // 切换角色状态
    void walk_update(); // 计算并更新角色的位置
    void control_update(); // 控制角色移动
    void on_enter_tile(); // 进入新格子时触发：草地减速、熔岩计数、拾取护盾

public:
    Player(Maze&);
    ~Player();

    void update(); // 根据按键以及角色状态更新角色的位置
    void draw() const; // 将角色绘制到屏幕

    Coordinate get_curr_coord() const { return curr_coor; }

    // 设置速度倍率（1.0 为正常速度，2.0 为两倍速），加速药水使用
    void set_speed_multiplier(float multiplier) { speed_multiplier = multiplier; }
    float get_speed_multiplier() const { return speed_multiplier; }

    // —— 护盾 / 受击查询接口 ——
    Vector2 get_position() const { return position; }
    int  get_shield() const { return shieldHp; }
    int  get_lava_count() const { return lavaCount; }
    bool has_shield() const { return shieldHp > 0; }
    bool is_hurting() const { return hurtTimer > 0.0f; }
    void break_shield() { shieldHp = 0; }

    void reset(Maze& maze);
};

#endif
