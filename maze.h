//迷宫的相关数据信息
#ifndef MAZE_H
#define MAZE_H

#include "raylib.h"
#include <vector>
#include <unordered_map>
#include <string>

//随机迷宫生成，输出文本迷宫
void generateMazefile(const std::string& fileName,int width,int height);

const float TILE_WIDTH=64.0F; // 地块宽度
const float TILE_HEIGHT=64.0F; // 地块高度

// 地块的种类（数值必须与任务书规定的迷宫文件格式一致）
// -1 起点、-2 终点、0 普通地面、1 墙、2 草地、3 熔岩
// 4 为护盾道具格（不在迷宫文件中出现，仅由程序运行时写入）
enum TileType {
    START=-1,
    END=-2,
    FLOOR=0,
    WALL=1,
    GRASS=2,
    LAVA=3,
    SHIELD=4
};

// 地块的地图坐标
struct Coordinate{
    int x,y;
};

// 地块
struct Tile{
    TileType type;
    Vector2 position; // 地块的屏幕像素坐标
};

struct Maze{
    private:
        std::unordered_map<TileType, Texture2D> textures; // 所有地块贴图
        std::vector<std::vector<Tile>> tiles; // 使用二维矩阵存储所有地块 title[y][x]代表第y行第x列的格子
        Coordinate start_coord{-1, -1}; // 起点坐标
        Coordinate end_coord{-1, -1};  // 终点坐标

        void load_textures(); // 读取所有贴图到显存
        void load_maze(const std::string&); // 读取地图文件

    public:
        Maze(const std::string&);
        ~Maze();

        int get_width() const;
        int get_height() const;

        void draw(); // 将地图绘制到屏幕
        Coordinate get_start_coord() const; // 获取起点的地图坐标
        TileType get_tile_type(Coordinate) const; // 获取地块的类型
        Vector2 get_tile_position(Coordinate) const; // 获取地块的屏幕像素坐标

        Coordinate get_end_coord() const{ return end_coord; }//直接返回终点坐标
        void set_tile_type(Coordinate coor, TileType type); // 改格子类型（拾取道具后用）
};

#endif
