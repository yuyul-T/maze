// 怪兽模块：怪兽会自动追踪小人
#ifndef MONSTER_H
#define MONSTER_H
#include "raylib.h"
#include "maze.h"
#include <vector>

//带权最短路径：参数：maze迷宫，from起点，to终点；返回值：从from到to的路径（包含起点和终点），走不通则返回空数组
std::vector<Coordinate> WeightedShortestPath(const Maze& maze, Coordinate from, Coordinate to);

//怪兽：史莱姆  行为逻辑：每隔固定时间，用带权最短路径算出“自己->小人当前位置”的路线，然后沿路线朝小人的方向走一格
struct Monster {
private:
    static constexpr float DEFAULT_STEP_INTERVAL = 1.0F;
    static constexpr float CATCH_DISTANCE = 24.0F;

    Texture2D texture;             //史莱姆贴图
    Coordinate coord;              //当前地图格子
    Vector2 position;              //当前像素位置
    Vector2 target_position;       //目标像素位置
    int curr_frame{0};             //当前动画帧（0~2）
    float frame_timer{0.0F};       //帧动画计时
    float step_timer{0.0F};        //距离下一次“走一格”的计时
    float step_interval{DEFAULT_STEP_INTERVAL};     //每1.0秒走一格
    float current_step_interval{DEFAULT_STEP_INTERVAL};
    int dir_row{0};                //贴图方向行：0下 1左 2右 3上
    const Maze* maze{nullptr};

    void choose_spawn();           //选择出生点：离小人起点最远的可走格子
    void update_step_interval();       // 根据当前地块更新移动间隔

public:
    Monster(const Maze& m);
    ~Monster();

    void reset(const Maze& m); //换地图后新的出生点
    void update(const Coordinate& player_coord, float dt = -1.0F);//每帧更新怪兽
    void draw() const;//绘制怪兽

    Coordinate get_coord() const { return coord; }//返回怪兽坐标
    
    //判断怪兽与玩家的像素位置是否足够接近
    bool caught(Vector2 player_position) const;
};

#endif
