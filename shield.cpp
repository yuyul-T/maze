#include "shield.h"

#include <cmath>

ShieldSystem::ShieldSystem(Maze& maze) {
    load_texture();
    reset(maze);
}

ShieldSystem::~ShieldSystem() {
    UnloadTexture(texture);
}

void ShieldSystem::load_texture() {
    Image image = LoadImage("../assets/shield.png");
    texture = LoadTextureFromImage(image);
    SetTextureFilter(texture, TEXTURE_FILTER_POINT);
    SetTextureWrap(texture, TEXTURE_WRAP_CLAMP);
    UnloadImage(image);
}

void ShieldSystem::reset(Maze& new_maze) {
    maze = &new_maze;
    pickups.clear();
    charges = 0;
    scan_pickups();
}

void ShieldSystem::scan_pickups() {
    if (maze == nullptr) {
        return;
    }

    for (int y = 0; y < maze->get_height(); ++y) {
        for (int x = 0; x < maze->get_width(); ++x) {
            Coordinate coord{x, y};

            if (maze->get_tile_type(coord) == SHIELD) {
                pickups.push_back(coord);
                maze->set_tile_type(coord, FLOOR);
            }
        }
    }
}

void ShieldSystem::update(Coordinate player_coord) {
    for (auto it = pickups.begin(); it != pickups.end(); ++it) {
        if (it->x != player_coord.x || it->y != player_coord.y) {
            continue;
        }

        if (charges < MAX_CHARGES) {
            ++charges;
        }

        pickups.erase(it);
        break;
    }
}

bool ShieldSystem::consume() {
    if (charges <= 0) {
        return false;
    }

    --charges;
    return true;
}

void ShieldSystem::clear() {
    charges = 0;
}

void ShieldSystem::draw_pickups() const {
    if (texture.id == 0) {
        return;
    }

    Rectangle source{
        0.5F,
        0.5F,
        static_cast<float>(texture.width) - 1.0F,
        static_cast<float>(texture.height) - 1.0F
    };

    for (const Coordinate& coord : pickups) {
        Rectangle destination{
            coord.x * TILE_WIDTH,
            coord.y * TILE_HEIGHT,
            TILE_WIDTH,
            TILE_HEIGHT
        };

        DrawTexturePro(texture, source, destination, {0.0F, 0.0F}, 0.0F, WHITE);
    }
}

void ShieldSystem::draw_aura(Vector2 player_position) const {
    if (!has_shield()) {
        return;
    }

    float time = GetTime() * 5.0F;
    float pulse = 3.0F * sinf(time);

    Vector2 center{
        player_position.x + TILE_WIDTH / 2.0F,
        player_position.y + TILE_HEIGHT / 2.0F
    };

    DrawCircle(center.x, center.y, 30.0F + pulse, Color{120, 200, 255, 60});
    DrawRing(
        center,
        27.0F + pulse,
        33.0F + pulse,
        32.0F,
        0.0F,
        360.0F,
        Color{90, 190, 255, 230}
    );
    DrawRing(
        center,
        20.0F + pulse * 0.5F,
        22.0F + pulse * 0.5F,
        32.0F,
        0.0F,
        360.0F,
        Color{200, 240, 255, 200}
    );
}