#include <raylib.h>
#include <format>
#include <cmath>
#include "maze.h"
#include "player.h"
#include "pathfind.h"
#include "monster.h"
#include "potion.h"

bool showPath=false;
std::vector<Point> path;
bool running=true;

//菜单新增变量
int menuSelect =0 ;
const int menuItemCount=3;
float animTime=0.0f;

// 失败原因文本（怪物抓到 / 熔岩踩两次）
const char* loseReason="The slime caught you!";

enum GameState
{
    STATE_MENU,//主菜单
    STATE_CREDITS,//介绍页面
    STATE_PLAY,//游戏中
    STATE_WIN,//胜利界面
    STATE_LOSE//失败界面（被怪兽抓到 / 熔岩踩两次）
};

//绘制带阴影文字工具函数
void DrawTextShadow(const char*text,int posX,int posY,int fontSize,Color frontColor,Color shadowColor)
{
    DrawText(text,posX+2,posY+2,fontSize,shadowColor);
    DrawText(text,posX,posY,fontSize,frontColor);
}

int main(){
    InitWindow(1280, 1280, "HBUT 程序设计综合实践项目：maze");
    SetTargetFPS(60);
    Maze *maze=nullptr;

    generateMazefile("maze_gen.txt",20,20);
    maze=new Maze("maze_gen.txt");

    GameState currentState=STATE_MENU;

    Player player(*maze);

    // 怪兽与加速药水（依赖当前这张迷宫）
    Monster *monster=new Monster(*maze);
    Potion *potion=new Potion(*maze);

    while (!WindowShouldClose()&&running){

        BeginDrawing();
        ClearBackground((Color){20,20,30,255});

        switch(currentState)
        {
            case STATE_MENU://游戏开始界面
            {
                DrawRectangleGradientV(0, 0, 1280, 1280, (Color){140, 170, 60, 255}, (Color){110, 140, 40, 255});
                animTime +=GetFrameTime();

                //大标题
                DrawTextShadow("MAZE GAME",320,220,110,(Color){70,100,30,255},DARKGREEN);

                //菜单选项文字位置
                const char* menuTexts[]={"START GAME","CREDITS","EXIT GAME"};
                int textY[]={620,700,780};

                for(int i=0;i<menuItemCount;i++)
                {
                    Color drawColor;
                    if(i==menuSelect)
                    {
                        //选中项：高亮，带呼吸闪烁
                        float blink = (sinf(animTime*3.5f)+1)/2.0f;
                        drawColor = Fade(WHITE,0.6f+blink*0.4f);
                    }
                    else
                    {
                        drawColor=(Color){60,85,30,180};
                    }
                    DrawTextShadow(menuTexts[i],460,textY[i],48,drawColor,BLACK);
                }

                if(IsKeyPressed(KEY_UP))
                {
                    menuSelect--;
                    if(menuSelect<0) menuSelect=menuItemCount-1;
                }
                if(IsKeyPressed(KEY_DOWN))
                {
                    menuSelect++;
                    if(menuSelect>=menuItemCount) menuSelect=0;
                }
                if(IsKeyPressed(KEY_SPACE))
                {
                    if(menuSelect==0)
                    {
                        generateMazefile("maze_gen.txt",20,20);

                        delete maze;
                        maze=new Maze("maze_gen.txt");
                        player.reset(*maze);

                        // 新地图，怪兽重新出生，药水重新随机摆放
                        monster->reset(*maze);
                        potion->reset(*maze, player.get_curr_coord());

                        currentState=STATE_PLAY;
                        showPath=false;
                        path.clear();
                    }
                    else if(menuSelect==1)
                    {
                        currentState=STATE_CREDITS;
                    }
                    else if(menuSelect==2)
                    {
                        running = false;
                    }
                }
            }
            break;

            case STATE_CREDITS:
            {
                DrawRectangleGradientV(0, 0, 1280, 1280, (Color){140, 170, 60, 255}, (Color){110,140,40,255});
                DrawTextShadow("CREDITS", 440, 300, 72, (Color){70, 100, 30,255}, DARKGREEN);
                DrawTextShadow("HBUT Maze Project", 380, 450, 36, WHITE, BLACK);
                DrawTextShadow("Press SPACE to Back", 410, 600, 36, YELLOW, BLACK);

                if(IsKeyPressed(KEY_SPACE))
                {
                    currentState = STATE_MENU; // 空格回到主菜单
                }
            }
            break;


            case STATE_PLAY:
            {
                //游戏游玩逻辑
                player.update();

                // 怪兽：每 0.7 秒沿“到小人的带权最短路”走一格
                monster->update(player.get_curr_coord());
                // 药水：判定拾取、计算加速剩余时间、到点重生
                potion->update(player, player.get_curr_coord());

                if(IsKeyPressed(KEY_SPACE))
                {
                    showPath=!showPath;
                    if(showPath)
                    {
                        Coordinate playerPos=player.get_curr_coord();
                        Coordinate endPos=maze->get_end_coord();
                        path=BFSFindPath(*maze,Point(playerPos.y,playerPos.x),Point(endPos.y,endPos.x));
                    }
                }

                maze->draw();
                potion->draw();   // 药水画在地块上、小人下面
                player.draw();

                // 护盾光环：跟随人物实时像素坐标，与人物同频移动
                if(player.has_shield()){
                    float t = GetTime() * 5.0f;
                    float pulse = 3.0f * sinf(t);
                    Vector2 pos = player.get_position();
                    Vector2 center = {pos.x + TILE_WIDTH/2.0f,
                                      pos.y + TILE_HEIGHT/2.0f};

                    DrawCircle(center.x, center.y, 30+pulse, Color(120, 200, 255, 60));
                    DrawRing(center, 27+pulse, 33+pulse, 32, 0, 360, Color(90, 190, 255, 230));
                    DrawRing(center, 20+pulse*0.5f, 22+pulse*0.5f, 32, 0, 360, Color(200, 240, 255, 200));
                }

                monster->draw();  // 怪兽画在最上层，抓人时能看清

                //绘制路径：画小圆点标记路径
                if(showPath)
                {
                    for(Point& pt:path)
                    {
                        float px=pt.c*TILE_WIDTH+TILE_WIDTH/2.0f;
                        float py=pt.r*TILE_HEIGHT+TILE_HEIGHT/2.0f;
                        DrawCircle(px,py,14,ORANGE);
                        DrawCircle(px,py,8,YELLOW);
                    }
                }

                // 左上角状态栏面板，半透黑底
                DrawRectangle(5, 5, 330, 170, (Color){0, 0, 0, 160});
                DrawTextShadow(std::format("FPS: {}", GetFPS()).c_str(), 15, 15, 22, WHITE, BLACK);
                DrawTextShadow("SPACE : Toggle Path", 15, 45, 22, WHITE, BLACK);
                DrawTextShadow("Arrow Keys:Move", 15, 75, 22, WHITE, BLACK);
                // 护盾 / 熔岩次数 / 受击提示
                DrawTextShadow(std::format("Shield: {}  Lava: {}", player.get_shield(), player.get_lava_count()).c_str(),
                               15, 105, 20, SKYBLUE, BLACK);
                if(player.is_hurting()){
                    DrawTextShadow("HURT!", 210, 105, 20, RED, BLACK);
                }

                // 药水状态：加速剩余时间
                if(potion->effect_active())
                {
                    DrawTextShadow(std::format("POTION: x2 speed  {:.1f}s", potion->remaining()).c_str(),
                                   15, 135, 22, YELLOW, BLACK);
                }
                else
                {
                    DrawTextShadow("POTION: not active", 15, 135, 22, GRAY, BLACK);
                }

                Coordinate pCoord = player.get_curr_coord();
                Coordinate eCoord = maze->get_end_coord();
                if(pCoord.x==eCoord.x && pCoord.y==eCoord.y)
                {
                    currentState=STATE_WIN;
                    path.clear();
                }
                // 怪兽和小人站在同一格 -> 被抓
                else if(monster->caught(pCoord))
                {
                    loseReason = "The slime caught you!";
                    currentState=STATE_LOSE;
                    path.clear();
                }
                // 第二次踩熔岩（无护盾抵扣时）-> 失败
                else if(player.get_lava_count() >= 2)
                {
                    loseReason = "Lava caught you twice!";
                    currentState=STATE_LOSE;
                    path.clear();
                }
            }
            break;

            case STATE_WIN:
            {
                DrawRectangleGradientV(0, 0, 1280, 1280, (Color){20, 40, 20, 255}, (Color){35, 70, 35, 255});

                DrawTextShadow("YOU WIN!", 440, 360, 90, LIME, DARKGREEN);
                DrawTextShadow("You escaped the maze", 430, 480, 42, WHITE, BLACK);
                DrawTextShadow("Press SPACE to Return", 400, 600, 36, YELLOW, BLACK);

                if (IsKeyPressed(KEY_SPACE))
                {
                    currentState = STATE_MENU;
                    showPath = false;
                    path.clear();
                    // 重置玩家位置到起点
                    player.reset(*maze);
                }
            }
            break;

            case STATE_LOSE:
            {
                DrawRectangleGradientV(0, 0, 1280, 1280, (Color){60, 20, 20, 255}, (Color){95, 30, 30, 255});

                DrawTextShadow("GAME OVER", 400, 340, 100, RED, BLACK);
                DrawTextShadow(loseReason, 380, 470, 42, WHITE, BLACK);
                DrawTextShadow("Press SPACE to Return", 400, 600, 36, YELLOW, BLACK);

                if (IsKeyPressed(KEY_SPACE))
                {
                    currentState = STATE_MENU;
                    showPath = false;
                    path.clear();
                    player.reset(*maze);
                }
            }
            break;
        }

        EndDrawing();
    }
    delete monster;
    delete potion;
    delete maze;
    CloseWindow(); 
    return 0;
}
