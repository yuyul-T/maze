#include <raylib.h>
#include <format>
#include <cmath>
#include "maze.h"
#include "player.h"
#include "pathfind.h"
#include "monster.h"
#include "potion.h"
#include "shield.h"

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
    STATE_HOW_TO_PLAY,//玩法说明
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

// 绘制水平居中的阴影文字
void DrawCenteredShadowText(
    const char* text,
    int y,
    int fontSize,
    Color frontColor
)
{
    int textWidth = MeasureText(text, fontSize);
    int x = (1600 - textWidth) / 2;

    DrawTextShadow(text, x, y, fontSize, frontColor, BLACK);
}

int main(){
    InitWindow(1600, 1280, "HBUT 程序设计综合实践项目：maze");
    SetTargetFPS(60);
    Maze *maze=nullptr;

    generateMazefile("maze_gen.txt",20,20);
    maze=new Maze("maze_gen.txt");

    GameState currentState=STATE_MENU;

    ShieldSystem shield(*maze);//护盾

    Player player(*maze,shield);//玩家

    //怪兽与加速药水
    Monster *monster=new Monster(*maze);
    Potion *potion=new Potion(*maze);

    Camera2D gameCamera{};
    gameCamera.target = {0.0f, 0.0f};
    gameCamera.offset = {(float)320, 0.0f};
    gameCamera.rotation = 0.0f;
    gameCamera.zoom = 1.0f;

    while (!WindowShouldClose()&&running){

        BeginDrawing();
        ClearBackground((Color){20,20,30,255});

        switch(currentState)//游戏状态机，currentState存当前是哪一个界面
        {
            case STATE_MENU://游戏开始界面
            {
                DrawRectangleGradientV(0, 0, 1600, 1280, (Color){140, 170, 60, 255}, (Color){110, 140, 40, 255});
                animTime +=GetFrameTime();

                //大标题
                DrawCenteredShadowText("MAZE GAME",220,110,(Color){70,100,30,255});

                //菜单选项文字位置
                const char* menuTexts[]={"START GAME","HOW TO PLAY","EXIT GAME"};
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
                    int menuX=(1600-MeasureText(menuTexts[i],48))/2;
                    DrawTextShadow(menuTexts[i],menuX,textY[i],48,drawColor,BLACK);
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
                        shield.reset(*maze);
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
                        currentState=STATE_HOW_TO_PLAY;
                    }
                    else if(menuSelect==2)
                    {
                        running = false;
                    }
                }
            }
            break;

            case STATE_HOW_TO_PLAY:
            {
                DrawRectangleGradientV(0, 0, 1600, 1280,
                    (Color){110, 135, 55, 255},
                    (Color){60, 80, 35, 255}
                );

                DrawCenteredShadowText(
                    "HOW TO PLAY",
                    100,
                    72,
                    WHITE
                );

                // 内容面板
                DrawRectangle(
                    400, 220, 800, 640,
                    (Color){0, 0, 0, 110}
                );

                DrawRectangleLines(
                    400, 220, 800, 640, 
                    (Color){190, 220, 120, 180}
                );

                const char* instructions[] = {
                    "ARROW KEYS  -  Move",
                    "SPACE       -  Show or hide the safe path",
                    "GOAL        -  Reach the exit",
                    "GRASS       -  Slows your movement",
                    "LAVA        -  Consumes one shield",
                    "SHIELD      -  Absorbs one lava hit",
                    "POTION      -  Temporary x2 speed",
                    "SLIME       -  Tracks you through the maze"
                };

                for(int i = 0; i < 8; ++i)
                {
                    DrawCenteredShadowText(
                        instructions[i],
                        270 + i * 62,
                        28,
                        WHITE
                    );
                }

                DrawCenteredShadowText(
                    "Press SPACE to return",
                    910,
                    30,
                    YELLOW
                );

                if(IsKeyPressed(KEY_SPACE))
                {
                    currentState = STATE_MENU;
                }
            }
            break;

            case STATE_PLAY:
            {
                //游戏游玩逻辑
                player.update();

                shield.update(player.get_curr_coord());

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

                //右侧游戏区域
                BeginScissorMode(320,0,1280,1280);
                BeginMode2D(gameCamera);

                maze->draw();
                potion->draw();   // 药水画在地块上、小人下面
                shield.draw_pickups();
                player.draw();
                shield.draw_aura(player.get_position());
                monster->draw();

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

                EndMode2D();
                EndScissorMode();

                // 左上角状态栏面板，半透黑底
                DrawRectangle(0,0,320,1280,WHITE);
                DrawRectangle(320-2,0,2,1280,(Color){80, 110, 120, 255});

                //FPS情况
                DrawText(std::format("FPS: {}", GetFPS()).c_str(), 28,30,22,(Color){70,70,70,255});
                //护盾
                DrawText("SHIELD",28,110,30,(Color){30,90,160,255});
                DrawText(std::format("{} / {}",shield.get_charges(),ShieldSystem::MAX_CHARGES).c_str(),
                    28,155,36,
                    (Color){25,25,25,255});
                //岩浆
                DrawText("LAVA HITS",
                    28, 300, 30,
                    (Color){180, 70, 20, 255});
                DrawText(std::format("{} / 2", player.get_lava_count()).c_str(),
                    28, 345, 36,
                    (Color){25, 25, 25, 255});
                DrawText("Two hits end the run.",
                    28,395,18,
                    (Color){90, 90, 90, 255});
                //药水
                DrawText("POTION",
                    28, 490, 30,
                    (Color){160, 115, 0, 255});
                if(potion->effect_active())
                {
                    DrawText(std::format("x2 speed  {:.1f}s",potion->remaining()).c_str(),
                    28, 535, 26,
                    (Color){135, 95, 0, 255});
                }else{
                    DrawText("Not active",28,535,26,(Color){110, 110, 110, 255});
                }

                //路径
                DrawText("SAFE PATH",
                    28, 630, 30,
                    (Color){35, 120, 55, 255});
                DrawText(showPath ? "Visible" : "Hidden",
                    28, 675, 26,
                    showPath ? (Color){35, 120, 55, 255} : (Color){110, 110, 110, 255});

                Coordinate pCoord = player.get_curr_coord();
                Coordinate eCoord = maze->get_end_coord();
                if(pCoord.x==eCoord.x && pCoord.y==eCoord.y)
                {
                    currentState=STATE_WIN;
                    path.clear();
                }
                // 怪兽和小人站在同一格 -> 被抓
                else if(monster->caught(player.get_position()))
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
                DrawRectangleGradientV(0, 0, 1600, 1280, (Color){20, 45, 25, 255}, (Color){45, 90, 50, 255});

                DrawCenteredShadowText("YOU WIN!",300,96,LIME);
                DrawCenteredShadowText("You escaped the maze.",450,40,WHITE);
                DrawRectangle(580, 530, 440, 2,(Color){140, 220, 140, 180});
                DrawCenteredShadowText("Press SPACE to return to menu",650,30,YELLOW);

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
                DrawRectangleGradientV(0, 0, 1600, 1280, (Color){65, 20, 20, 255}, (Color){105, 35, 35, 255});

                DrawCenteredShadowText("GAME OVER", 300, 96, RED);
                DrawCenteredShadowText(loseReason, 450,40,WHITE);
                DrawRectangle(580, 530, 440, 2,(Color){240, 130, 130, 180});
                DrawCenteredShadowText("Press SPACE to return to menu",650,30,YELLOW);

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
