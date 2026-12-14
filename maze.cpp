#include "maze.h"
#include "shield.h"
#include "terrain_effect.h"
#include <fstream>
#include <iostream>
#include<utility>
#include<algorithm>
#include <random>
#include<chrono>
#include <vector>
#include <queue>
#include <filesystem>
using namespace std;

//将所有迷宫图片读入显存
void Maze::load_textures(){
    Image end_image = LoadImage("../assets/end.png");//将图片从硬盘中读取出来放到image里
    textures[END] = LoadTextureFromImage(end_image);//把原始像素上传到显卡变成Texture2D
    UnloadImage(end_image);//上传成功后释放这块内存

    Image start_image = LoadImage("../assets/start.png");
    textures[START] = LoadTextureFromImage(start_image);
    UnloadImage(start_image);

    Image floor_image = LoadImage("../assets/floor.png");
    textures[FLOOR] = LoadTextureFromImage(floor_image);
    UnloadImage(floor_image);

    Image wall_image = LoadImage("../assets/wall.png");
    textures[WALL] = LoadTextureFromImage(wall_image);
    UnloadImage(wall_image);

    Image grass_image = LoadImage("../assets/grass.png");
    textures[GRASS] = LoadTextureFromImage(grass_image);
    UnloadImage(grass_image);

    Image lava_image = LoadImage("../assets/lava.png");
    textures[LAVA] = LoadTextureFromImage(lava_image);
    UnloadImage(lava_image);
}

int Maze::get_width() const
{
    if(tiles.empty()) return 0;
    return tiles[0].size();
}
int Maze::get_height() const
{
    if(tiles.empty()) return 0;
    return tiles.size();    
}

//读取迷宫文件，maze_file：迷宫文本文件
void Maze::load_maze(const std::string& maze_file){
    std::ifstream ifs(maze_file);
    if(!ifs.is_open()){
        cout<<"Failed to open "<< maze_file <<endl;
        exit(1);
    }

    int row, column;
    ifs>>row>>column;//读取文件里迷宫的行数和列数

    //先循环每一列，在循环每一行
    for(int r=0; r<row; ++r){
        std::vector<Tile> tile_row;//保存这一行的所有格子
        for(int c=0; c<column; ++c){
            int value;
            ifs>>value;
            TileType type=static_cast<TileType>(value);//强制转换
            tile_row.push_back({
                .type = type,
                .position = {c*TILE_WIDTH, r*TILE_HEIGHT}
            });
            if(type==START){
                start_coord={c, r};
            }
            if(type==END){
                end_coord={c, r};
            }
        }
        tiles.push_back(std::move(tile_row));
    }
}

//构造函数，先加载贴图，再读取地图文件
Maze::Maze(const std::string& maze_file){
    load_textures();
    load_maze(maze_file);
}

Maze::~Maze(){
    //将所有迷宫图片从显存中删除
    for(std::pair<TileType,Texture2D> item: textures){
        UnloadTexture(item.second);
    }
}

//在屏幕上绘制迷宫
void Maze::draw() {
    for(const auto& row : tiles){
        for(const auto& tile : row){//遍历每一个格子
            auto texture_it = textures.find(tile.type);

            if(texture_it == textures.end()) continue;//找不到贴图就跳过
            
            Rectangle src = {
                0.5f,
                0.5f,
                texture_it->second.width - 1.0f,
                texture_it->second.height - 1.0f
            };
            Rectangle dest = {
                tile.position.x,
                tile.position.y,
                TILE_WIDTH,
                TILE_HEIGHT
            };
            DrawTexturePro(texture_it->second, src, dest, {0.0f,0.0f}, 0.0f, WHITE);
            //贴图绘制函数，参数分别为贴图、源截取矩形、目标位置矩形、旋转原点、旋转角度、颜色调色
        }
    }
}

// 修改格子类型（拾取护盾道具后，把该格改为普通地面）
void Maze::set_tile_type(Coordinate coor, TileType type){
    tiles[coor.y][coor.x].type = type;
}
