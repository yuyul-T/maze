// 怪兽模块：怪兽会自动追踪小人
#ifndef MONSTER_H
#define MONSTER_H

#include "raylib.h"
#include "maze.h"
#include <vector>

/*
    带权最短路径（Dijkstra 算法）
    参数：maze 迷宫，from 起点，to 终点
    返回值：从 from 到 to 的路径（包含起点和终点），走不通则返回空数组
    行走代价与任务书一致：普通地块 1，草地 3，熔岩 1000，墙不能走
*/
std::vector<Coordinate> WeightedShortestPath(const Maze& maze, Coordinate from, Coordinate to);

/*
    怪兽：史莱姆
    行为逻辑：每隔固定时间，用带权最短路径算出“自己 -> 小人当前位置”的路线，
              然后沿路线朝小人的方向走一格
*/
struct Monster {
private:
    Texture2D texture;             // 贴图：assets/slime.png（3 帧 × 4 个方向）
    Coordinate coord;              // 当前所在的地图格子
    Vector2 position;              // 当前像素位置（格子左上角）
    Vector2 target_position;       // 正在走向的像素位置
    int curr_frame{0};             // 当前动画帧（0~2）
    float frame_timer{0.0F};       // 帧动画计时
    float step_timer{0.0F};        // 距离下一次“走一格”的计时
    float step_interval{0.7F};     // 每 0.7 秒走一格（比小人慢一点，喝了药水能甩开）
    int dir_row{0};                // 贴图方向行：0下 1左 2右 3上
    const Maze* maze{nullptr};

    void choose_spawn();           // 选择出生点：离小人起点最远的可走格子
public:
    Monster(const Maze& m);
    ~Monster();

    void reset(const Maze& m);                          // 换地图时重新出生
    // 每帧调用；dt 传负数时自动使用 GetFrameTime()（传正数便于测试快进时间）
    void update(const Coordinate& player_coord, float dt = -1.0F);
    void draw() const;                                  // 绘制怪兽

    Coordinate get_coord() const { return coord; }
    // 怪兽和小人站在同一格 -> 抓到
    bool caught(const Coordinate& player_coord) const {
        return coord.x == player_coord.x && coord.y == player_coord.y;
    }
};

#endif
