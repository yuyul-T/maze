#ifndef TERRAIN_EFFECT_H
#define TERRAIN_EFFECT_H

#include "maze.h"

struct ShieldSystem;

struct TerrainEnterResult {
    bool lava_damage{false};
    bool shield_absorbed{false};
};

struct TerrainEffect {
    static constexpr float GRASS_SPEED_SCALE = 1.0F / 3.0F;
    static constexpr float GRASS_SPAWN_RATE = 0.15F;
    static constexpr float LAVA_SPAWN_RATE = 0.08F;

    static constexpr int GRASS_MONSTER_COST = 3;
    static constexpr int LAVA_MONSTER_COST = 1000;

    static bool can_player_enter(TileType type);
    static bool is_safe_path_tile(TileType type);
    static bool can_monster_enter(TileType type);
    static bool is_monster_spawn_tile(TileType type);
    static int monster_move_cost(TileType type);
    static float player_speed_scale(TileType type);

    TerrainEnterResult on_enter(
        TileType type,
        ShieldSystem& shield,
        bool invulnerable
    );

    void reset();

    float get_speed_scale() const { return speed_scale; }
    int get_lava_count() const { return lava_count; }

private:
    float speed_scale{1.0F};
    int lava_count{0};
    TileType last_type{FLOOR};
};

#endif