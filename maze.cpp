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
#include <functional>
using namespace std;

//将所有迷宫图片读入显存
void Maze::load_textures(){
    Image end_image = LoadImage("../assets/end.png");//从磁盘中读取end.png，加载成image
    textures[END] = LoadTextureFromImage(end_image);
    SetTextureFilter(textures[END], TEXTURE_FILTER_POINT);
    SetTextureWrap(textures[END], TEXTURE_WRAP_CLAMP);//贴图超出范围时候拉伸边缘像素，不重复平铺
    UnloadImage(end_image);//Image已经转成Texture了，内存里的原图可以释放，节省内存

    Image start_image = LoadImage("../assets/start.png");
    textures[START] = LoadTextureFromImage(start_image);
    SetTextureFilter(textures[START] , TEXTURE_FILTER_POINT);
    SetTextureWrap(textures[START] , TEXTURE_WRAP_CLAMP);
    UnloadImage(start_image);

    Image floor_image = LoadImage("../assets/floor.png");
    textures[FLOOR] = LoadTextureFromImage(floor_image);
    SetTextureFilter(textures[FLOOR], TEXTURE_FILTER_POINT);
    SetTextureWrap(textures[FLOOR], TEXTURE_WRAP_CLAMP);
    UnloadImage(floor_image);

    Image wall_image = LoadImage("../assets/wall.png");
    textures[WALL] = LoadTextureFromImage(wall_image);
    SetTextureFilter(textures[WALL], TEXTURE_FILTER_POINT);
    SetTextureWrap(textures[WALL], TEXTURE_WRAP_CLAMP);
    UnloadImage(wall_image);

    Image grass_image = LoadImage("../assets/grass.png");
    textures[GRASS] = LoadTextureFromImage(grass_image);
    SetTextureFilter(textures[GRASS], TEXTURE_FILTER_POINT);
    SetTextureWrap(textures[GRASS], TEXTURE_WRAP_CLAMP);
    UnloadImage(grass_image);

    Image lava_image = LoadImage("../assets/lava.png");
    textures[LAVA] = LoadTextureFromImage(lava_image);
    SetTextureFilter(textures[LAVA], TEXTURE_FILTER_POINT);
    SetTextureWrap(textures[LAVA], TEXTURE_WRAP_CLAMP);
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
            TileType type=static_cast<TileType>(value);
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

//获得起点坐标
Coordinate Maze::get_start_coord() const{
    return start_coord;
}

//获得地块类型：参数coor：地块坐标，返回值：coor位置地块的类型
TileType Maze::get_tile_type(const Coordinate coor) const{
    return tiles[coor.y][coor.x].type;
}

//获得地块的屏幕位置：参数coor：地块坐标，返回值：coor位置地块的屏幕显示位置
Vector2 Maze::get_tile_position(const Coordinate coor) const{
    return tiles[coor.y][coor.x].position;
}

//迷宫生成（Randomized Prim + Growing Tree）
const vector<pair<int, int>> DIRS4 = {
    {-1, 0}, {1, 0}, {0, -1}, {0, 1}
};

// BFS检查起点能否到终点
bool is_connected_20(const vector<vector<int>>& grid, int sx, int sy, int ex, int ey)
{
    const int w = 20;
    const int h = 20;

    vector<vector<bool>> vis(h, vector<bool>(w, false));
    queue<pair<int, int>> q;
    q.push({sx, sy});
    vis[sy][sx] = true;

    while (!q.empty())
    {
        pair<int, int> cur = q.front();
        q.pop();

        int x = cur.first;
        int y = cur.second;

        if (x == ex && y == ey)
        {
            return true;
        }

        for (size_t i = 0; i < DIRS4.size(); ++i)
        {
            int dx = DIRS4[i].first;
            int dy = DIRS4[i].second;
            int nx = x + dx;
            int ny = y + dy;

            if (nx >= 0 && nx < w && ny >= 0 && ny < h)
            {
                if (!vis[ny][nx] && TerrainEffect::is_safe_path_tile(static_cast<TileType>(grid[ny][nx])))
                {
                    vis[ny][nx] = true;
                    q.push({nx, ny});
                }
            }
        }
    }
    return false;
}

// 随机深度递归优先算法得到迷宫通道
void dfs_carve(int x, int y, vector<vector<int>>& grid, mt19937& rng)
{
    grid[y][x] = FLOOR;
    auto dirs = DIRS4;
    std::shuffle(dirs.begin(), dirs.end(), rng);
    for (auto [dx, dy] : dirs)
    {
        // 向前跳2格，中间一格是隔墙
        int nx = x + dx * 2;
        int ny = y + dy * 2;
        // 边界限制：不能超出 [1,18]
        if (nx >= 1 && nx <= 18 && ny >= 1 && ny <= 18 && grid[ny][nx] == WALL)
        {
            //打通中间隔墙
            grid[y + dy][x + dx] = FLOOR;
            dfs_carve(nx, ny, grid, rng);//递归，继续从新格子挖
        }
    }
}

//生成地图文件
void generateMazefile(const string& fileName, int width, int height)
{
    std::filesystem::remove(fileName);//删除旧文件
    const int w = 20;
    const int h = 20;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

    // 循环生成，直到起点(1,1)到终点(18,18)连通
    bool ok = false;
    vector<vector<int>> grid;
    while (!ok)
    {
        grid.assign(h, vector<int>(w, WALL));
        dfs_carve(1, 1, grid, rng);

        // 强制打通终点区域
        grid[18][18] = FLOOR;
        grid[17][18] = FLOOR;
        ok=is_connected_20(grid,1,1,18,18);

        // 安全破墙（制造多条通路，只拆两边都是通路的墙）
        int breakWallCount = 10;
        uniform_int_distribution<int> pos_x(2, 17);
        uniform_int_distribution<int> pos_y(2, 17);
        uniform_int_distribution<int> dir_dist(0,3);
        for(int i=0; i<breakWallCount; i++)
        {
            int rx = pos_x(rng);
            int ry = pos_y(rng);
            if(grid[ry][rx] != WALL) continue;

            int dx[] = {0,0,-1,1};
            int dy[] = {-1,1,0,0};
            int d = dir_dist(rng);
            int ax = rx + dx[d];
            int ay = ry + dy[d];
            int bx = rx - dx[d];
            int by = ry - dy[d];

            if(ax>=1 && ax<=18 && ay>=1 && ay<=18
            && bx>=1 && bx<=18 && by>=1 && by<=18
            && grid[ay][ax]==FLOOR && grid[by][bx]==FLOOR)
            {
                grid[ry][rx] = FLOOR;
            }
        }
        
        // 随机打开少量边缘格，避免右侧和底部形成连续的双层墙
        const int edgeOpeningCount = 18;
        uniform_int_distribution<int> edgePos(2, 17);

        for(int i = 0; i < edgeOpeningCount; ++i)
        {
            int edgeY = edgePos(rng);
            if(grid[edgeY][18] == WALL)
            {
                grid[edgeY][18] = FLOOR;
            }

            int edgeX = edgePos(rng);
            if(grid[18][edgeX] == WALL)
            {
                grid[18][edgeX] = FLOOR;
            }
        }

        //生成草、岩浆、护盾
        float grassRate = TerrainEffect::GRASS_SPAWN_RATE;
        float lavaRate = TerrainEffect::LAVA_SPAWN_RATE;
        float shieldRate = ShieldSystem::SPAWN_RATE;
        uniform_real_distribution<float> prob(0,1);
        for(int y=1; y<=18; y++)
        {
            for(int x=1; x<=18; x++)
            {
                if(grid[y][x] == FLOOR)
                {
                    float r = prob(rng);
                    if(r < grassRate)
                    {
                        grid[y][x] = GRASS;
                    }
                    else if(r < grassRate + lavaRate)
                    {
                        grid[y][x] = LAVA;
                    }
                    else if(r < grassRate + lavaRate + shieldRate)
                    {
                        grid[y][x] = SHIELD;
                    }
                }
            }
        }
        grid[1][1] = START;

        grid[1][2]=FLOOR;
        grid[2][1]=FLOOR;

        grid[18][18]=END;

        // BFS校验：起点(1,1) 终点(18,18)，岩浆不可通行
        ok = is_connected_20(grid, 1, 1, 18, 18);
    }

    ofstream out(fileName);
    out << w << " " << h << "\n";
    for(int y=0; y<h; y++)
    {
        for(int x=0; x<w; x++)
        {
            out << grid[y][x] << " ";
        }
        out << "\n";
    }
    out.close();
}

// 修改格子类型（拾取护盾道具后，把该格改为普通地面）
void Maze::set_tile_type(Coordinate coor, TileType type){
    tiles[coor.y][coor.x].type = type;
}
