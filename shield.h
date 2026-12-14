#ifndef SHIELD_H
#define SHIELD_H

#include "maze.h"
#include "raylib.h"
#include <vector>

struct ShieldSystem {
    static constexpr int MAX_CHARGES = 5;//护盾最多使用次数
    static constexpr float SPAWN_RATE = 0.04F;//护盾生成概率

    ShieldSystem(Maze& maze);
    ~ShieldSystem();

    ShieldSystem(const ShieldSystem&) = delete;//禁用拷贝构造函数，保护性作用
    ShieldSystem& operator=(const ShieldSystem&) = delete;//禁用删除拷贝赋值运算符

    void reset(Maze& maze);
    void update(Coordinate player_coord);
    void draw_pickups() const;//绘制护盾图标
    void draw_aura(Vector2 player_position) const;//绘制护盾光环效果

    bool consume();//护盾消耗
    void clear()
    {
        charges = 0;
    }//清楚护盾系统

    int get_charges() const { return charges; }//玩家剩余护盾
    bool has_shield() const { return charges > 0; }//玩家是否有护盾

private:
    Maze* maze{nullptr};
    Texture2D texture{};
    std::vector<Coordinate> pickups;//存放还没有拾取的护盾道具坐标
    int charges=0;//玩家当前护盾数量

    void load_texture();//加载护盾图片纹理
    void scan_pickups();
};

#endif