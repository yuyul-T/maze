#include "shield.h"
#include "terrain_effect.h"
#include <fstream>
#include <iostream>
#include <utility>
#include <algorithm>
#include <random>
#include <chrono>
#include <vector>
#include <queue>
#include <filesystem>
using namespace std;

//迷宫生成（Randomized Prim + Growing Tree）
//迷宫生成方向表：左、右、上、下
const vector<pair<int, int>> DIRS4 = {
    {-1, 0}, {1, 0}, {0, -1}, {0, 1}
};

// 广度优先搜索BFS检查起点能否到终点
bool is_connected_20(const vector<vector<int>>& grid, int sx, int sy, int ex, int ey)
{
    const int w = 20;
    const int h = 20;

    //标记某一格是否有被走过
    vector<vector<bool>> vis(h, vector<bool>(w, false));//一个h行、w列的二维布尔数组，全部初始化为false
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

        for (int i = 0; i < DIRS4.size(); ++i)
        {
            int dx = DIRS4[i].first;
            int dy = DIRS4[i].second;
            int nx = x + dx;
            int ny = y + dy;

            //查看这个点是否有探索过，没有访问过则放入队列里面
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

//深度递归优先算法得到迷宫通道
void dfs_carve(int x, int y, vector<vector<int>>& grid, mt19937& rng)//rng为随机数发生器
{
    grid[y][x] = FLOOR;
    auto dirs = DIRS4;//复制四个方向
    std::shuffle(dirs.begin(), dirs.end(), rng);//shuffle是随机打乱函数，将四个方向顺序随机打乱
    for(auto [dx,dy] : dirs)
    {
        //向前跳2格，中间一格是隔墙
        int nx = x + dx * 2;
        int ny = y + dy * 2;
        //边界限制：不能超出 [1,18]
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
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());//用当前时间作为种子，使每次迷宫随机不同

    //循环生成，直到起点(1,1)到终点(18,18)连通
    bool ok=false;
    vector<vector<int>> grid;
    while (!ok)
    {
        grid.assign(h, vector<int>(w, WALL));//将迷宫全部格子初始化为墙
        dfs_carve(1, 1, grid, rng);//生成随机迷宫

        // 强制打通终点区域
        grid[18][18] = FLOOR;
        grid[17][18] = FLOOR;
        ok=is_connected_20(grid,1,1,18,18);//生成迷宫后检查一遍是否连通

        //安全破墙（制造多条通路，只拆两边都是通路的墙），针对整个地图
        int breakWallCount = 10;
        uniform_int_distribution<int> pos_x(2, 17);//随机x坐标，范围为2~17
        uniform_int_distribution<int> pos_y(2, 17);//随机y坐标，范围为2~17
        uniform_int_distribution<int> dir_dist(0,3);//随机方向
        for(int i=0; i<breakWallCount; i++)
        {
            int rx = pos_x(rng);//随机一个x坐标
            int ry = pos_y(rng);//随机一个y坐标
            if(grid[ry][rx] != WALL) continue;

            int dx[] = {0,0,-1,1};
            int dy[] = {-1,1,0,0};
            int d = dir_dist(rng);//随机取0~3一个数存到d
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
        
        //避免右侧和底部形成连续的双层墙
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
        float grassRate = TerrainEffect::GRASS_SPAWN_RATE;//草地生成概率
        float lavaRate = TerrainEffect::LAVA_SPAWN_RATE;//岩浆生成概率
        float shieldRate = ShieldSystem::SPAWN_RATE;//护盾道具生成概率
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