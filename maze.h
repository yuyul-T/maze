//迷宫的相关数据信息
#ifndef MAZE_H
#define MAZE_H
#include "raylib.h"
#include <vector>
#include <unordered_map>
#include <string>

//随机迷宫生成，输出文本迷宫
void generateMazefile(const std::string& fileName,int width,int height);

//每个地块的宽度和高度
const float TILE_WIDTH=64.0F; 
const float TILE_HEIGHT=64.0F; 

//地块种类：-1起点、-2终点、0普通地面、1墙、2草地、3熔岩、4为护盾地图标记，加载后由ShieldSystem接管并替换为普通地面
enum TileType {
    START=-1,
    END=-2,
    FLOOR=0,
    WALL=1,
    GRASS=2,
    LAVA=3,
    SHIELD=4
};

//地块的地图坐标
struct Coordinate{
    int x,y;
};

//地块的屏幕像素坐标和地块类型
struct Tile{
    TileType type;
    Vector2 position;
};

//地图对象，管理整张地图
struct Maze{
    private:
        std::unordered_map<TileType, Texture2D> textures; //所有地块贴图
        std::vector<std::vector<Tile>> tiles; //tiles[y][x]代表第y行第x列的格子
        Coordinate start_coord{-1, -1}; //起点坐标
        Coordinate end_coord{-1, -1};  //终点坐标

        void load_textures(); // 读取所有贴图到显存
        void load_maze(const std::string&); // 读取地图文件

    public:
        Maze(const std::string&);
        ~Maze();
        int get_width() const;//地图列数
        int get_height() const;//地图行数

        void draw(); //将地图绘制到屏幕
        Coordinate get_start_coord() const { return start_coord; } // 获取起点地图坐标

        TileType get_tile_type(Coordinate coor) const { 
            return tiles[coor.y][coor.x].type; 
        } //获取地块类型

        Vector2 get_tile_position(Coordinate coor) const {
            return tiles[coor.y][coor.x].position;
        }//获取地块屏幕像素坐标
        
        Coordinate get_end_coord() const{ return end_coord; }//直接返回终点坐标
        
        void set_tile_type(Coordinate coor, TileType type); //改格子类型（拾取道具后用）
};
#endif
