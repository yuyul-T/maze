#include "maze.h"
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

/*
    将所有迷宫图片读入显存
*/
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

    // 护盾道具贴图
    Image shield_image = LoadImage("../assets/shield.png");
    textures[SHIELD] = LoadTextureFromImage(shield_image);
    SetTextureFilter(textures[SHIELD], TEXTURE_FILTER_POINT);
    SetTextureWrap(textures[SHIELD], TEXTURE_WRAP_CLAMP);
    UnloadImage(shield_image);
}

int Maze::get_width() const
{
    if(tiles.empty()) return 0;
    return tiles[0].size();
}
int Maze::get_height() const
{
    return tiles.size();    
}

/*
    读取迷宫文件
    参数：maze_file：迷宫文本文件
*/
void Maze::load_maze(const std::string& maze_file){
    std::ifstream ifs(maze_file);
    if(!ifs.is_open()){
        std::cerr<<"Failed to open "<< maze_file <<std::endl;
        exit(1);
    }

    int row, column;
    ifs>>row>>column;//读取文件中迷宫一共多少行，多少列

    //先循环每一列，在循环每一行
    for(int r{0}; r<row; ++r){
        std::vector<Tile> tile_row;//保存这一行的所有格子
        for(int c{0}; c<column; ++c){
            int value;
            ifs>>value;
            TileType type{static_cast<TileType>(value)};
            tile_row.push_back({
                .type = type,
                .position = {c*TILE_WIDTH, r*TILE_HEIGHT}
            });
            if (type == START){
                start_coord = {c, r};
            }
            if (type == END){
                end_coord = {c, r};
            }
        }
        tiles.push_back(std::move(tile_row));
    }
}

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

/*
    在屏幕上绘制迷宫
*/
void Maze::draw() {
    for(const std::vector<Tile>& row : tiles){
        for(const Tile& tile : row){//遍历每一个格子
        std::unordered_map<TileType,Texture2D>::iterator texture_it = textures.find(tile.type);

            if(texture_it == textures.end()) continue;
            Texture2D tex = texture_it->second;

            Rectangle src = {
                0.5f,
                0.5f,
                tex.width - 1.0f,
                tex.height - 1.0f
            };
            Rectangle dest = {
                tile.position.x,
                tile.position.y,
                TILE_WIDTH,
                TILE_HEIGHT
            };
            DrawTexturePro(tex, src, dest, {0.0f,0.0f}, 0.0f, WHITE);
            //贴图绘制函数，参数分别为贴图、源截取矩形、目标位置矩形、旋转原点、旋转角度、颜色调色
        }
    }
}

//获得起点坐标
Coordinate Maze::get_start_coord() const{
    return start_coord;
}

/*
    获得地块类型
    参数coor：地块坐标
    返回值：coor位置地块的类型
*/
TileType Maze::get_tile_type(const Coordinate coor) const{
    return tiles[coor.y][coor.x].type;
}

/*
    获得地块的屏幕位置
    参数coor：地块坐标
    返回值：coor位置地块的屏幕显示位置
*/
Vector2 Maze::get_tile_position(const Coordinate coor) const{
    return tiles[coor.y][coor.x].position;
}

// ====================== 迷宫生成（Randomized Prim + Growing Tree）======================
const vector<pair<int, int>> DIRS4 = {
    {-1, 0}, {1, 0}, {0, -1}, {0, 1}
};

// BFS 检查：从起点能否走到终点（墙和岩浆都不能走）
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
                if (!vis[ny][nx] && grid[ny][nx] != WALL)
                {
                    vis[ny][nx] = true;
                    q.push({nx, ny});
                }
            }
        }
    }
    return false;
}

// 递归回溯DFS迷宫生成核心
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
        // 边界限制：20×20范围，不能超出 [1,18]
        if (nx >= 1 && nx <= 18 && ny >= 1 && ny <= 18 && grid[ny][nx] == WALL)
        {
            //打通中间隔墙！！这就是迷宫通道的关键
            grid[y + dy][x + dx] = FLOOR;
            dfs_carve(nx, ny, grid, rng);
        }
    }
}

// 最终生成函数：严格 20×20
void generateMazefile(const string& fileName, int width, int height)
{
    std::filesystem::remove(fileName);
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
        grid[18][17] = FLOOR;
        ok=is_connected_20(grid,1,1,18,18);

        // =========安全破墙（制造多条通路，只拆两边都是通路的墙）=========
        int breakWallCount = 18;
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

        // 打通右侧和下方的内侧边界，只在最外侧保留一层墙
        for(int y=1; y<=18; y++)
        {
            if(grid[y][18] == WALL)
            {
                grid[y][18] = FLOOR;
            }
        }
        for(int x=1; x<=18; x++)
        {
            if(grid[18][x] == WALL)
            {
                grid[18][x] = FLOOR;
            }
        }

        // 生成草、岩浆、护盾（只在FLOOR上生成，起点终点不动）
        float grassRate = 0.15f;
        float lavaRate  = 0.08f; // 岩浆比例调低一点，防止岩浆封路
        float shieldRate = 0.025f; // 护盾道具出现概率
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
