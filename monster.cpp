#include "monster.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <queue>
#include <tuple>
#include <vector>

using namespace std;

namespace {

// 四个方向：上、下、左、右（与地图行列对应）
const int DR[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};

// 进入某个格子要付出的代价，-1 表示不能走
int tile_cost(TileType type) {
    switch (type) {
        case GRASS: return 3;      // 草地：至少 3
        case LAVA:  return 1000;   // 熔岩：至少 1000（怪兽会尽量绕开）
        case WALL:  return -1;     // 墙：不能走
        default:    return 1;      // 普通地面 / 起点 / 终点
    }
}

}  // namespace

/*
    Dijkstra 带权最短路
    数据结构：dist 二维数组记录“到每个格子的最小代价”，
              prev 二维数组记录“这个格子是从哪个格子走过来的”，用于回溯路径，
              优先队列（小根堆）每次取出当前代价最小的格子扩展
*/
std::vector<Coordinate> WeightedShortestPath(const Maze& maze, Coordinate from, Coordinate to) {
    const int rows = maze.get_height();
    const int cols = maze.get_width();
    if (rows <= 0 || cols <= 0) return {};

    vector<vector<int>> dist(rows, vector<int>(cols, numeric_limits<int>::max()));
    vector<vector<Coordinate>> prev(rows, vector<Coordinate>(cols, Coordinate{-1, -1}));

    using Node = tuple<int, int, int>;  // <当前代价, 行, 列>
    priority_queue<Node, vector<Node>, greater<Node>> pq;

    dist[from.y][from.x] = 0;
    pq.emplace(0, from.y, from.x);

    while (!pq.empty()) {
        auto [cost, r, c] = pq.top();
        pq.pop();
        if (cost != dist[r][c]) continue;  // 过期的旧记录，跳过

        if (r == to.y && c == to.x) break; // 已经找到终点

        for (int k = 0; k < 4; ++k) {
            int nr = r + DR[k];
            int nc = c + DC[k];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;

            int w = tile_cost(maze.get_tile_type(Coordinate{nc, nr}));
            if (w < 0) continue;  // 墙

            int new_cost = cost + w;
            if (new_cost < dist[nr][nc]) {
                dist[nr][nc] = new_cost;
                prev[nr][nc] = Coordinate{c, r};
                pq.emplace(new_cost, nr, nc);
            }
        }
    }

    // 终点不可达
    if (dist[to.y][to.x] == numeric_limits<int>::max()) return {};

    // 从终点沿 prev 往回走，得到倒序路径，再翻转
    vector<Coordinate> path;
    Coordinate cur = to;
    while (!(cur.x == from.x && cur.y == from.y)) {
        path.push_back(cur);
        cur = prev[cur.y][cur.x];
        if (cur.x < 0) return {};  // 理论上不会发生，兜底
    }
    path.push_back(from);
    reverse(path.begin(), path.end());
    return path;
}

Monster::Monster(const Maze& m) {
    Image slime_image{LoadImage("../assets/slime.png")};
    texture = LoadTextureFromImage(slime_image);
    SetTextureFilter(texture, TEXTURE_FILTER_POINT);  // 像素风，不做平滑
    UnloadImage(slime_image);

    reset(m);
}

Monster::~Monster() {
    UnloadTexture(texture);
}

/*
    出生点：从起点做一次 BFS，选“步数最远”的可走格子
    这样保证怪兽不会一开局就贴在小人脸上
*/
void Monster::choose_spawn() {
    if (maze == nullptr) return;

    const int rows = maze->get_height();
    const int cols = maze->get_width();
    const Coordinate start = maze->get_start_coord();

    vector<vector<int>> steps(rows, vector<int>(cols, -1));
    queue<Coordinate> q;
    steps[start.y][start.x] = 0;
    q.push(start);

    Coordinate best = start;
    int best_steps = -1;

    while (!q.empty()) {
        Coordinate cur = q.front();
        q.pop();

        TileType type = maze->get_tile_type(cur);
        // 只考虑普通地面和草地作为出生点，熔岩/墙/起点终点都不要
        if (type != WALL && type != LAVA && type != START && type != END) {
            if (steps[cur.y][cur.x] > best_steps) {
                best_steps = steps[cur.y][cur.x];
                best = cur;
            }
        }

        for (int k = 0; k < 4; ++k) {
            int nr = cur.y + DR[k];
            int nc = cur.x + DC[k];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;
            if (steps[nr][nc] != -1) continue;
            if (maze->get_tile_type(Coordinate{nc, nr}) == WALL) continue;
            steps[nr][nc] = steps[cur.y][cur.x] + 1;
            q.push(Coordinate{nc, nr});
        }
    }

    coord = best;
}

void Monster::reset(const Maze& m) {
    maze = &m;
    choose_spawn();
    position = maze->get_tile_position(coord);
    target_position = position;
    step_timer = 0.0f;
    curr_frame = 0;
    frame_timer = 0.0f;
    dir_row = 0;
}

// 每帧更新：先做走路动画，再按计时器决定要不要走下一格
void Monster::update(const Coordinate& player_coord, float dt) {
    if (maze == nullptr) return;
    if (dt < 0.0f) dt = GetFrameTime();

    // 1. 走路动画：让像素位置朝目标格平滑移动
    Vector2 delta = {target_position.x - position.x, target_position.y - position.y};
    float distance = std::sqrt(delta.x * delta.x + delta.y * delta.y);
    float speed = TILE_WIDTH / step_interval;  // 正好在一个 step_interval 内走完一格
    float step = speed * dt;

    if (distance > 0.5f) {
        position.x += delta.x / distance * step;
        position.y += delta.y / distance * step;
        if (distance <= step) position = target_position;
    }

    // 2. 帧动画（3 帧循环）
    frame_timer += dt;
    if (frame_timer >= 0.1f) {
        frame_timer = 0.0f;
        curr_frame = (curr_frame + 1) % 3;
    }

    // 3. 计时到了，就重新算一次“到小人的最短路”，然后走一格
    step_timer += dt;
    if (step_timer >= step_interval) {
        step_timer = 0.0f;

        std::vector<Coordinate> path = WeightedShortestPath(*maze, coord, player_coord);
        if (path.size() >= 2) {
            Coordinate next = path[1];  // path[0] 是当前格子，path[1] 才是下一格
            // 根据走的方向选贴图的行：0下 1左 2右 3上
            if (next.y < coord.y) dir_row = 3;
            else if (next.y > coord.y) dir_row = 0;
            else if (next.x < coord.x) dir_row = 1;
            else if (next.x > coord.x) dir_row = 2;

            coord = next;
            target_position = maze->get_tile_position(coord);
        }
    }
}

void Monster::draw() const {
    const float frame_w = 48.0f;
    const float frame_h = 48.0f;
    Rectangle src{static_cast<float>(curr_frame) * frame_w,
                  static_cast<float>(dir_row) * frame_h,
                  frame_w, frame_h};
    // 和小人一样，贴图左上角偏移 8 像素，让 48×48 的角色居中在 64×64 的格子里
    DrawTextureRec(texture, src, {position.x + 8.0f, position.y + 8.0f}, WHITE);
}
