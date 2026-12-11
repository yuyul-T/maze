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

int TerrainEffect::monster_move_cost(TileType type) {
    switch (type) {
        case GRASS:
            return GRASS_MONSTER_COST;
        case LAVA:
            return LAVA_MONSTER_COST;
        case WALL:
            return -1;
        default:
            return 1;
    }
}

float TerrainEffect::monster_step_interval(TileType type, float base_interval) {
    return type == GRASS
        ? base_interval * GRASS_MONSTER_INTERVAL_MULTIPLIER
        : base_interval;
}

float TerrainEffect::player_speed_scale(TileType type) {
    return type == GRASS ? GRASS_SPEED_SCALE : 1.0F;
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
        return {true, true};
    }

    ++lava_count;
    return {true, false};
}

void TerrainEffect::reset() {
    speed_scale = 1.0F;
    lava_count = 0;
    last_type = FLOOR;
}