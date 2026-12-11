#ifndef SHIELD_H
#define SHIELD_H

#include "maze.h"
#include "raylib.h"
#include <vector>

struct ShieldSystem {
    static constexpr int MAX_CHARGES = 5;
    static constexpr float SPAWN_RATE = 0.025F;

    explicit ShieldSystem(Maze& maze);
    ~ShieldSystem();

    ShieldSystem(const ShieldSystem&) = delete;
    ShieldSystem& operator=(const ShieldSystem&) = delete;

    void reset(Maze& maze);
    void update(Coordinate player_coord);
    void draw_pickups() const;
    void draw_aura(Vector2 player_position) const;

    bool consume();
    void clear();

    int get_charges() const { return charges; }
    bool has_shield() const { return charges > 0; }

private:
    Maze* maze{nullptr};
    Texture2D texture{};
    std::vector<Coordinate> pickups;
    int charges{0};

    void load_texture();
    void scan_pickups();
};

#endif