#include "potion.h"

#include "player.h"

#include <cmath>
#include <random>

using namespace std;

Potion::Potion(const Maze& m) {
    reset(m, m.get_start_coord());
}

void Potion::reset(const Maze& m, Coordinate player_coord) {
    maze = &m;
    effect_remaining = 0.0f;
    respawn_timer = 0.0f;
    bob_time = 0.0f;
    on_map = false;
    spawn_random_tile(player_coord);
}

//随机挑一个可走的空地放药水：
//只放在普通地面或草地上，且与小人当前位置至少隔4格，避免一转身就捡到
void Potion::spawn_random_tile(Coordinate player_coord) {
    if (maze == nullptr) return;

    static mt19937 rng(random_device{}());
    const int rows = maze->get_height();
    const int cols = maze->get_width();

    //均匀整数随机分布0-19
    uniform_int_distribution<int> row_dist(0, rows - 1);
    uniform_int_distribution<int> col_dist(0, cols - 1);

    //随机找格子放药水
    for(int attempt=0;attempt<300;++attempt) {
        Coordinate candidate{col_dist(rng), row_dist(rng)};
        TileType type=maze->get_tile_type(candidate);
        if(type!=FLOOR && type!=GRASS) continue;  // 墙上、熔岩上、起点终点都不放

        //曼哈顿距离
        int manhattan = abs(candidate.x - player_coord.x) + abs(candidate.y - player_coord.y);
        if (manhattan < 4) continue;                   // 离小人太近

        coord = candidate;
        on_map = true;
        return;
    }

    // 兜底：实在找不到合适位置就不刷新，等下一轮
    on_map = false;
}

// 每帧更新：处理加速计时、拾取判定、重生倒计时
void Potion::update(Player& player,Coordinate player_coord,float dt) {
    if (maze == nullptr) return;

    if (dt < 0.0f) dt = GetFrameTime();//调用GetFrameTime来获得这一帧的时间

    bob_time += dt;//药水上下飘动时间

    //加速效果倒计时
    if(effect_remaining > 0.0f) {
        effect_remaining -= dt;
        if (effect_remaining <= 0.0f) {
            effect_remaining = 0.0f;
            player.set_speed_multiplier(1.0f);  // 效果结束，速度恢复正常
            respawn_timer = RESPAWN_TIME;       // 开始倒计时刷新下一瓶
        }
    }

    //小人踩到药水->喝下
    if (on_map && player_coord.x == coord.x && player_coord.y == coord.y) {
        on_map = false;
        effect_remaining = EFFECT_TIME;//加速药水持续时间
        player.set_speed_multiplier(SPEED_MULTIPLIER);//游戏人物速度变为2.0F
    }

    //图上没有药水、也没有加速效果时，倒计时结束后重生
    if (!on_map && effect_remaining <= 0.0f) {
        respawn_timer -= dt;
        if (respawn_timer <= 0.0f) {
            spawn_random_tile(player_coord);
        }//如果倒计时结束后就重新找格子放置药水
    }
}

//药水用图形函数画出来
//一个发光的小瓶子，瓶里是橙色液体，上下轻轻浮动
void Potion::draw() const {
    if (!on_map) return;

    float cx = coord.x * TILE_WIDTH + TILE_WIDTH / 2.0f;
    //药水y坐标随时间上下晃动
    float cy = coord.y * TILE_HEIGHT + TILE_HEIGHT / 2.0f + sinf(bob_time * 3.0f) * 4.0f;

    //外圈光晕，做光晕呼吸效果
    float glow = 0.18f + 0.10f * (sinf(bob_time * 4.0f) + 1.0f) / 2.0f;
    DrawCircleV({cx, cy}, 22.0f, Fade(GOLD, glow));

    //瓶身
    DrawRectangleRounded({cx - 10.0f, cy - 8.0f, 20.0f, 26.0f}, 0.25f, 6,
                         (Color){200, 235, 255, 190});
    // 液体
    DrawRectangleRounded({cx - 8.0f, cy + 3.0f, 16.0f, 13.0f}, 0.25f, 6,
                         (Color){255, 140, 40, 255});
    // 瓶颈
    DrawRectangle(static_cast<int>(cx - 4.0f), static_cast<int>(cy - 17.0f), 8, 10,
                  (Color){200, 235, 255, 190});
    // 瓶塞
    DrawRectangle(static_cast<int>(cx - 5.0f), static_cast<int>(cy - 21.0f), 10, 4,
                  (Color){150, 90, 40, 255});
    // 高光
    DrawRectangle(static_cast<int>(cx - 4.0f), static_cast<int>(cy + 5.0f), 3, 6,
                  Fade(WHITE, 0.7f));

    // 两个向上的小箭头，提示“加速”
    DrawTriangle({cx + 12.0f, cy + 2.0f}, {cx + 18.0f, cy - 6.0f}, {cx + 24.0f, cy + 2.0f},
                 Fade(YELLOW, 0.85f));
    DrawTriangle({cx + 12.0f, cy + 12.0f}, {cx + 18.0f, cy + 4.0f}, {cx + 24.0f, cy + 12.0f},
                 Fade(YELLOW, 0.85f));
}
