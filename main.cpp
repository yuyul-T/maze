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

    //地图
    Maze *maze=nullptr;
    generateMazefile("maze_gen.txt",20,20);
    maze=new Maze("maze_gen.txt");

    //游戏主页
    GameState currentState=STATE_MENU;

    ShieldSystem shield(*maze);//护盾
    Player player(*maze,shield);//玩家
    Monster *monster=new Monster(*maze);//怪兽
    Potion *potion=new Potion(*maze);//药水

    while (!WindowShouldClose()&&running){

        BeginDrawing();
        ClearBackground(BLACK);

        switch(currentState)//游戏状态机，currentState存当前是哪一个界面
        {
            case STATE_MENU://游戏开始界面
            {
                DrawRectangle(0,0,1600,1280,DARKGREEN);
                DrawRectangle(0,0,1600,1280,Fade(LIGHTGRAY,0.30f));

                animTime +=GetFrameTime();//动画计时

                //大标题
                DrawCenteredShadowText("MAZE GAME",220,110,RAYWHITE);

                //菜单选项文字位置
                const char* menuTexts[]={"START GAME","HOW TO PLAY","EXIT GAME"};
                int textY[]={620,700,780};

                for(int i=0;i<menuItemCount;i++)
                {
                    Color drawColor;//保存颜色变量
                    if(i==menuSelect)
                    {
                        //选中项：高亮，带呼吸闪烁
                        float blink = (sinf(animTime*3.5f)+1)/2.0f;
                        drawColor=Fade(PINK,0.7f+blink*0.3f);
                    }
                    else
                    {
                        drawColor=RAYWHITE;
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
                        shield.reset(*maze);//地块
                        player.reset(*maze);//玩家   
                        monster->reset(*maze);//怪兽
                        potion->reset(*maze, player.get_curr_coord());//药水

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
                DrawRectangle(0,0,1600,1280,DARKGREEN);
                DrawRectangle(0,0,1600,1280,Fade(LIGHTGRAY,0.30f));
                //内容面板
                DrawCenteredShadowText("HOW TO PLAY",100,72,RAYWHITE);
                DrawRectangle(400,220,800,640,RAYWHITE);
                DrawRectangleLines(400,220,800,640,GREEN);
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

                for(int i=0;i<8;++i)
                {
                    DrawCenteredShadowText(instructions[i],270+i*62,28,DARKGREEN);
                }

                DrawCenteredShadowText("Press SPACE to return",910,30,PINK);

                if(IsKeyPressed(KEY_SPACE))
                {
                    currentState = STATE_MENU;
                }
            }
            break;

            case STATE_PLAY:
            {
                player.update();//游戏人物
                shield.update(player.get_curr_coord());//地块和护盾
                monster->update(player.get_curr_coord());//怪兽：每0.7秒沿“到小人的带权最短路”走一格
                potion->update(player,player.get_curr_coord());//药水：判定拾取、计算加速剩余时间、到点重生

                if(IsKeyPressed(KEY_SPACE))
                {
                    showPath=!showPath;
                    if(showPath)
                    {
                        Coordinate playerPos=player.get_curr_coord();//获取玩家当前坐标
                        Coordinate endPos=maze->get_end_coord();//获取迷宫终点
                        path=BFSFindPath(*maze,Point(playerPos.y,playerPos.x),Point(endPos.y,endPos.x));//广度优先搜索寻路函数
                    }
                }

                //右侧游戏区域
                BeginScissorMode(0,0,1280,1280);

                maze->draw();
                potion->draw();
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

                EndScissorMode();

                //右侧游戏情况描述
                DrawRectangle(1280,0,320,1280,WHITE);
                DrawRectangle(1280,0,2,1280,GRAY);

                //FPS情况
                DrawText(std::format("FPS: {}", GetFPS()).c_str(),1308,30,22,DARKGRAY);
                //护盾
                DrawText("SHIELD",1308,110,30,BLUE);
                DrawText(std::format("{} / {}",shield.get_charges(),ShieldSystem::MAX_CHARGES).c_str(),
                    1308,155,36,
                    BLACK);
                //岩浆
                DrawText("LAVA HITS",1308,300,30,ORANGE);
                DrawText(std::format("{} / 2", player.get_lava_count()).c_str(),
                    1308, 345, 36,
                    BLACK);
                DrawText("Two hits end the run.",1308,395,18,DARKGRAY);
                //药水
                DrawText("POTION",1308,490,30,GOLD);
                if(potion->effect_active())
                {
                    DrawText(std::format("x2 speed  {:.1f}s",potion->remaining()).c_str(),
                    1308,535,26,
                    BROWN);
                }else{
                    DrawText("Not active",1308,535,26,GRAY);
                }

                //路径
                DrawText("SAFE PATH",1308,630,30,GREEN);
                DrawText(showPath ? "Visible" : "Hidden",
                    1308,675,26,
                    showPath ? GREEN : GRAY);

                Coordinate pCoord=player.get_curr_coord();
                Coordinate eCoord=maze->get_end_coord();
                if(pCoord.x==eCoord.x && pCoord.y==eCoord.y)
                {
                    currentState=STATE_WIN;
                    path.clear();
                }
                //怪兽和小人站在同一格->被抓
                else if(monster->caught(player.get_position()))
                {
                    loseReason = "The slime caught you!";
                    currentState=STATE_LOSE;
                    path.clear();
                }
                //第二次踩熔岩->失败
                else if(player.get_lava_count()>=2)
                {
                    loseReason = "Lava caught you twice!";
                    currentState=STATE_LOSE;
                    path.clear();
                }
            }
            break;

            case STATE_WIN:
            {
                DrawRectangle(0,0,1600,1280,DARKGREEN);
                DrawRectangle(360,280,880,600,RAYWHITE);

                DrawRectangleLines(360,280,880,600,GREEN);

                DrawCenteredShadowText("YOU ESCAPED!",360,72,DARKGREEN);
                DrawCenteredShadowText("You found the exit.",480,34,DARKGRAY);
                DrawRectangle(610,570,380,2,GREEN);
                DrawCenteredShadowText("Press SPACE to return to menu",640,28,DARKGREEN);

                if(IsKeyPressed(KEY_SPACE))
                {
                    currentState = STATE_MENU;
                    showPath = false;
                }
            }
            break;

            case STATE_LOSE:
            {
                DrawRectangle(0,0,1600,1280,MAROON);

                DrawRectangle(360,280,880,600,RAYWHITE);
                DrawRectangleLines(360,280,880,600,PINK);

                DrawCenteredShadowText("GAME OVER",360,78,MAROON);
                DrawCenteredShadowText(loseReason,480,34,DARKGRAY);
                DrawRectangle(610,570,380,2,PINK);
                DrawCenteredShadowText("Press SPACE to return to menu",640,28,MAROON);

                if(IsKeyPressed(KEY_SPACE))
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
