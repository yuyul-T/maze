#ifndef TERRAIN_EFFECT_H
#define TERRAIN_EFFECT_H

#include "maze.h"

struct ShieldSystem;//护盾系统结构体

//保存玩家踩到特殊地块之后的效果
struct TerrainEnterResult {
    bool lava_damage=false;
    bool shield_absorbed=false;
};

struct TerrainEffect {
    static constexpr float GRASS_SPEED_SCALE = 0.5f;//草地速度
    static constexpr float GRASS_SPAWN_RATE = 0.15F;//草地概率
    static constexpr float LAVA_SPAWN_RATE = 0.08F;//岩浆概率

    static bool can_player_enter(TileType type);//玩家能否走进这个格子
    static bool is_safe_path_tile(TileType type);//检验是否为安全道路
    static bool can_monster_enter(TileType type);//怪兽是否能进入这个格子
    static bool is_monster_spawn_tile(TileType type);//格子是否允许生成怪兽
    static int monster_move_cost(TileType type);
    static float player_speed_scale(TileType type);//玩家在这块地上的速率

    TerrainEnterResult on_enter(
        TileType type,
        ShieldSystem& shield,
        bool invulnerable//玩家处于无敌状态
    );//类型为TerrainEnterResult的一个函数，返回值为两个布尔值

    void reset();//重置

    float get_speed_scale() const { return speed_scale; }//玩家当前速度
    int get_lava_count() const { return lava_count; }//玩家喷到岩浆次数

private:
    float speed_scale=1.0F; 
    int lava_count=0;
    TileType last_type{FLOOR};//保存玩家上一格所在地块类型
};

#endif