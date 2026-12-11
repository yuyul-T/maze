//定义角色相关的信息
#ifndef PLAYER_H
#define PLAYER_H
#include "raylib.h"
#include "maze.h"
#include "terrain_effect.h"

struct ShieldSystem;

// 当前角色的状态
enum PlayerState{
    STANDING = -1,DOWN, LEFT, RIGHT, UP 
};

struct Player{
private:
    Texture2D texture; //角色贴图
    Vector2 position; //角色当前在屏幕上的位置
    PlayerState state{STANDING};//初始状态，静止
    Rectangle curr_frame_rectangle{0,0, 48.0F, 48.0F}; //当前动画帧在贴图中的矩形区域
    int curr_frame{0}; //当前关键帧编号
    float timer{0.0F}; //动画计时器
    Coordinate curr_coor; //当前地图坐标
    Vector2 target_position; //目标位置，角色需要移动到的位置
    float speed{80}; //基础移动速度
    Maze* maze=nullptr; //迷宫对象

    TerrainEffect terrain;//玩家在地图上的形态

    float speed_multiplier{1.0F};//药水加速倍率

    float hurtTimer{0.0f}; //受伤效果持续时间
    float invulnTimer{0.0f}; //无敌时间
    ShieldSystem* shield{nullptr};//指向护盾系统指针

    void determine_frame_rectangle(); //计算当前应显示的关键帧
    void turn(PlayerState); // 切换角色状态
    void walk_update(); // 计算并更新角色的位置
    void control_update(); // 控制角色移动
    
    void on_enter_tile(); // 进入新格子时触发：草地减速、熔岩计数、拾取护盾

public:
    Player(Maze& maze,ShieldSystem& shield);
    ~Player();

    void update(); //每帧更新玩家
    void draw() const; //绘制玩家

    Coordinate get_curr_coord() const { return curr_coor; }//返回当前地图坐标

    //设置速度倍率（1.0为正常速度，2.0为两倍速）
    void set_speed_multiplier(float multiplier) { speed_multiplier = multiplier; }//药水设置倍率
    float get_speed_multiplier() const { return speed_multiplier; }//查询当前倍率

    Vector2 get_position() const { return position; }//返回像素位置

    int  get_lava_count() const { return terrain.get_lava_count(); }//返回熔岩受伤次数
    bool is_hurting() const { return hurtTimer > 0.0f; }

    void reset(Maze& maze);//换地图或重开时重置玩家
};

#endif
