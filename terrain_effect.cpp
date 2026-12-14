#include "terrain_effect.h"
#include "shield.h"

bool TerrainEffect::can_player_enter(TileType type) {
    return type != WALL;
}

bool TerrainEffect::is_safe_path_tile(TileType type) {
    return type != WALL && type != LAVA;
}

bool TerrainEffect::can_monster_enter(TileType type) {
    return type != WALL;
}

bool TerrainEffect::is_monster_spawn_tile(TileType type) {
    return type == FLOOR || type == GRASS;
}

//如果怪兽走的是墙，则返回-1，不让怪兽走
int TerrainEffect::monster_move_cost(TileType type) {
   if(type==WALL)
   {
        return -1;
   }
   return 1;
}

float TerrainEffect::player_speed_scale(TileType type) {
    return type == GRASS ? GRASS_SPEED_SCALE : 1.0F;//如果是grass则返回GRASS_SPEED_SCALE，如果不是则返回1.0f
}

TerrainEnterResult TerrainEffect::on_enter(
    TileType type,
    ShieldSystem& shield,
    bool invulnerable
) {
    speed_scale = player_speed_scale(type);

    // 保留原代码的触发方式：连续相同地块类型不重复结算。
    if (type == last_type) {
        return {};
    }

    last_type = type;

    if (type != LAVA || invulnerable) {
        return {};
    }

    if (shield.consume()) {
        return {true,true};
    }//如果玩家踩到岩浆且护盾保护成功，则返回双true

    ++lava_count;//如果护盾没有保护成功，则受岩浆伤害次数+1
    return {true, false};
}

void TerrainEffect::reset() {
    speed_scale = 1.0F;
    lava_count = 0;
    last_type = FLOOR;
}