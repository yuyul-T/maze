#include <raylib.h>
#include <format>
#include <cmath>
#include "maze.h"
#include "player.h"
#include"pathfind.h"

bool showPath=false;
std::vector<Point> path;
Font cnFont; // 中文字体

// 游戏状态：进行中 / 胜利 / 失败
enum GameState { PLAYING, WIN, LOSE };

int main(){
    InitWindow(1280, 1280, "HBUT 程序设计综合实践项目：maze");
    cnFont = LoadFont("C:/Windows/Fonts/msyh.ttc"); // 加载微软雅黑（含中文字形）
    Maze maze("../assets/maze0.txt");
    Player player(maze);
    GameState state = PLAYING;

    while (!WindowShouldClose()){

        if(state == PLAYING){
            player.update();

            // 到达终点 → 胜利
            if(player.get_curr_coord().x == maze.get_end_coord().x &&
               player.get_curr_coord().y == maze.get_end_coord().y){
                state = WIN;
            }

            // 第二次踩熔岩（无护盾抵扣时）→ 失败
            if(player.get_lava_count() >= 2){
                state = LOSE;
            }

            if(IsKeyPressed(KEY_SPACE))
            {
                showPath=!showPath;
                if(showPath)
                {
                    Coordinate playerPos=player.get_curr_coord();
                    Coordinate endPos=maze.get_end_coord();
                    path=BFSFindPath(maze,Point(playerPos.y,playerPos.x),Point(endPos.y,endPos.x));
                }
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        maze.draw();
        player.draw();

        // 护盾光环：跟随人物实时像素坐标，与人物同频移动
        if(player.has_shield()){
            float t = GetTime() * 5.0f;
            float pulse = 3.0f * sinf(t);
            Vector2 pos = player.get_position();
            // 与角色贴图偏移一致（+8），取格子中心
            Vector2 center = {pos.x + TILE_WIDTH/2.0f,
                              pos.y + TILE_HEIGHT/2.0f};

            // 半透明能量罩
            DrawCircle(center.x, center.y, 30+pulse, Color(120, 200, 255, 60));
            // 外层粗环
            DrawRing(center, 27+pulse, 33+pulse, 32, 0, 360, Color(90, 190, 255, 230));
            // 内层细环
            DrawRing(center, 20+pulse*0.5f, 22+pulse*0.5f, 32, 0, 360, Color(200, 240, 255, 200));
        }

        //绘制路径：画小圆点标记路径
        if(showPath && state == PLAYING)
        {
            for(Point& pt:path)
            {
                float px=pt.c*TILE_WIDTH+TILE_WIDTH/2.0f;
                float py=pt.r*TILE_HEIGHT+TILE_HEIGHT/2.0f;
                DrawCircle(px,py,12,BLACK);
            }
        }

        // HUD：护盾值 / 熔岩次数 / 受击提示
        DrawText(std::format("FPS: {}", GetFPS()).c_str(), 5, 5, 20, WHITE);
        DrawText("SPACE:Toggle Path",5,30,20,BLACK);
        DrawText(std::format("Shield: {}  Lava: {}", player.get_shield(), player.get_lava_count()).c_str(),
                 5, 55, 20, BLACK);
        if(player.is_hurting()){
            DrawText("HURT!", 5, 80, 22, RED);
        }

        // 胜利 / 失败提示：半透明遮罩 + 文字在窗口正中间（中文用中文字体绘制）
        if(state == WIN || state == LOSE){
            DrawRectangle(0, 0, 1280, 1280, Color{0,0,0,150});
            const char* msg = (state == WIN) ? "YOU WIN! " : "YOU LOSE! ";
            Color col = (state == WIN) ? GREEN : RED;
            int fontSize = 40;
            Vector2 size = MeasureTextEx(cnFont, msg, fontSize, 1.0f);
            DrawTextEx(cnFont, msg,
                {(1280 - size.x)/2, (1280 - size.y)/2},
                fontSize, 1.0f, col);
        }
        EndDrawing();
    }
    CloseWindow();
    UnloadFont(cnFont);
    return 0;
}