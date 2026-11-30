// 加速药水模块
#ifndef POTION_H
#define POTION_H

#include "raylib.h"
#include "maze.h"

struct Player;  // 前置声明：药水要调用 Player 的速度倍率接口

/*
    加速药水：
    - 地图上同一时刻只存在一瓶，位置随机
    - 小人踩上去就喝掉，6 秒内移动速度 ×2
    - 喝掉 8 秒后在别的空地重新出现
*/
struct Potion {
private:
    const Maze* maze{nullptr};
    Coordinate coord{-1, -1};
    bool on_map{false};             // 药水是否在图上
    float effect_remaining{0.0F};   // 加速效果剩余秒数
    float respawn_timer{0.0F};      // 距离下次刷新还有多久
    float bob_time{0.0F};           // 上下浮动动画计时

    void spawn_random_tile(Coordinate player_coord);  // 随机找一个空地放药水

public:
    static constexpr float EFFECT_TIME = 6.0F;       // 加速持续 6 秒
    static constexpr float SPEED_MULTIPLIER = 2.0F;  // 速度变为 2 倍
    static constexpr float RESPAWN_TIME = 8.0F;      // 喝掉 8 秒后重生

    Potion(const Maze& m);

    void reset(const Maze& m, Coordinate player_coord);  // 换地图时重置
    // 每帧调用；dt 传负数时自动使用 GetFrameTime()（传正数便于单元测试快进时间）
    void update(Player& player, Coordinate player_coord, float dt = -1.0F);
    void draw() const;                                   // 绘制药水

    bool effect_active() const { return effect_remaining > 0.0F; }
    bool is_on_map() const { return on_map; }
    Coordinate get_coord() const { return coord; }
    float remaining() const { return effect_remaining; }
};

#endif
