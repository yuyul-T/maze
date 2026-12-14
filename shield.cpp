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
    UnloadImage(image);
}

void ShieldSystem::reset(Maze& new_maze) {
    maze = &new_maze;
    pickups.clear();
    charges = 0;
    scan_pickups();
}

//将有护盾的地块变成普通地面，将护盾的坐标暂存到pickups里，后续再去地块上渲染
void ShieldSystem::scan_pickups() {
    if (maze == nullptr) {
        return;
    }

    for (int y = 0; y < maze->get_height(); ++y) {
        for (int x = 0; x < maze->get_width(); ++x) {
            Coordinate coord{x,y};

            if (maze->get_tile_type(coord) == SHIELD) {
                pickups.push_back(coord);//将护盾地块坐标存到pickups里
                maze->set_tile_type(coord, FLOOR);
            }
        }
    }
}

//传玩家当前格子，判断玩家是否有走到护盾地块
void ShieldSystem::update(Coordinate player_coord) {
    for (auto it = pickups.begin(); it != pickups.end(); ++it) {
        if (it->x != player_coord.x || it->y != player_coord.y) {
            continue;
        }

        if (charges < MAX_CHARGES) {
            ++charges;
        }

        pickups.erase(it);//将护盾从pickups里面删除表示拾取到了护盾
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

//遍历所有还没有被拾取的护盾坐标，在这个坐标上绘制一层护盾
void ShieldSystem::draw_pickups() const {
    if (texture.id == 0) {
        return;
    }

    Rectangle source{
        0.5F,
        0.5F,
        static_cast<float>(texture.width) - 1.0F,
        static_cast<float>(texture.height) - 1.0F
    };//纹理截取区域

    for (const Coordinate& coord : pickups) {
        Rectangle destination{
            coord.x * TILE_WIDTH,
            coord.y * TILE_HEIGHT,
            TILE_WIDTH,
            TILE_HEIGHT
        };//绘制屏幕目标矩形

        DrawTexturePro(texture, source, destination, {0.0F, 0.0F}, 0.0F, WHITE);
    }
}

//绘制玩家拿到护盾后的效果
void ShieldSystem::draw_aura(Vector2 player_position) const {
    if (!has_shield()) {
        return;
    }

    float time = GetTime() * 5.0F;
    float pulse = 3.0F * sinf(time);//护盾光环效果

    //玩家格子中心点像素坐标
    Vector2 center{
        player_position.x + TILE_WIDTH / 2.0F,
        player_position.y + TILE_HEIGHT / 2.0F
    };

    //光环绘制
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