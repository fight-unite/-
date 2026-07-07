#include <iostream>
#include <easyx.h>
#include <windows.h>
#include  <graphics.h>
#include <vector>
#include <time.h>
#include <conio.h>
#pragma comment(lib,"libeasyx.a")
using namespace std;

class plance_fight
{
private:
    int width=800;
    int heigh=600;
public:

    struct plance
    {
        COORD position;
        POINT flag[3];
    };
    struct bat
    {
        COORD position;
    };

    vector<bat> battle;

    plance player= {400,550};

    bool end_game=false;
    int num=0;

    vector<plance> enemy;

    void player_location(COORD test,POINT flag[3])
    {
        flag[0]= {test.X,test.Y-15};
        flag[1]= {test.X-15,test.Y+15};
        flag[2]= {test.X+15,test.Y+15};
        return;
    }

    void enemy_location(COORD test,POINT flag[3])
    {
        flag[0]= {test.X,test.Y+15};
        flag[1]= {test.X-15,test.Y-15};
        flag[2]= {test.X+15,test.Y-15};
        return;
    }

    void clean_battle()
    {
        for(int i=battle.size()-1; i>=0; i--)
        {
            if( battle[i].position.Y<0 )
            {
                battle.erase( battle.begin()+i );
            }
        }
    }

    void shoot_plance()
    {
        for(int i=0; i<battle.size(); i++ )
        {
            for(int ii=0; ii<enemy.size(); ii++)
            {
                if( (enemy[ii].position.X-15)<=battle[i].position.X &&
                        (enemy[ii].position.X+15)>=battle[i].position.X &&
                        (enemy[ii].position.Y-15)<=battle[i].position.Y &&
                        (enemy[ii].position.Y+15)>=battle[i].position.Y )
                {
                    battle.erase( battle.begin()+i );
                    enemy.erase( enemy.begin()+ii );
                    num+=10;
                    return;
                }
            }
        }
    }

    void set_battle()
    {
        clean_battle();

        shoot_plance();

        for(auto& i:battle)
        {
            i.position.Y-=8;
            setfillcolor(YELLOW);
            setcolor(YELLOW);
            fillcircle(i.position.X,i.position.Y,3);
        }
    }

    void clean_enemy()
    {
        for(int i=enemy.size()-1; i>=0; i--)
        {
            if( enemy[i].position.Y>600 )
            {
                enemy.erase( enemy.begin()+i );
            }
        }
    }

    void set_enemy()
    {
        clean_enemy();

        for(int i=0; i<enemy.size(); i++)
        {
            enemy[i].position.Y+=2;
            setfillcolor(RED);
            setcolor(RED);
            enemy_location( enemy[i].position,enemy[i].flag );
            fillpolygon(enemy[i].flag,3);

            for(int ii=0; ii<3; ii++)
            {
                if( (enemy[i].position.X-15)<=player.flag[ii].x &&
                        (enemy[i].position.X+15)>=player.flag[ii].x &&
                        (enemy[i].position.Y-15)<=player.flag[ii].y &&
                        (enemy[i].position.Y+15)>=player.flag[ii].y )
                {
                    end_game=true;
                }
            }
        }
    }

    void move_option()
    {

        set_battle();

        set_enemy();

        player_location(player.position,player.flag);
        setfillcolor(GREEN);
        setcolor(GREEN);
        fillpolygon(player.flag,3);

        char textbook[50];
        sprintf(textbook,"·ÖÊý:%d",num);
        outtextxy(10,10,textbook);
    }

    void defult()
    {
        initgraph(800,600);
        setbkcolor(BLACK);
        cleardevice();

        BeginBatchDraw();
        player_location(player.position,player.flag);
        setfillcolor(GREEN);
        setcolor(GREEN);
        fillpolygon(player.flag,3);
    }

    void run()
    {
        srand((unsigned)time(NULL));
        defult();
        int shoot=0,times=0,enemy_time=0;
        while( !end_game )
        {
            times++;
            enemy_time++;
            if( enemy_time>50 && enemy.size()<10  )
            {
                COORD set_enemy= {rand()%760+20,rand()%200+20};
                enemy.push_back({set_enemy.X,set_enemy.Y});
                enemy_location( enemy[enemy.size()-1].position,enemy[enemy.size()-1].flag );
                enemy_time=0;
            }
            shoot=battle.size();
            cleardevice();
            move_option();
            if(GetAsyncKeyState(VK_SPACE)&0x8000 && times>10 && shoot<5  )
            {
                times=0;
                shoot++;
                battle.push_back({player.position.X,player.position.Y-15});
            }
            if(GetAsyncKeyState(VK_UP)&0x8000 && player.position.Y>20)
            {
                player.position.Y-=10;
            }
            if(GetAsyncKeyState(VK_DOWN)&0x8000 && player.position.Y<580)
            {
                player.position.Y+=10;
            }
            if(GetAsyncKeyState(VK_LEFT)&0x8000 && player.position.X>20)
            {
                player.position.X-=10;
            }
            if(GetAsyncKeyState(VK_RIGHT)&0x8000 && player.position.X<780)
            {
                player.position.X+=10;
            }
            FlushBatchDraw();
            Sleep(30);

        }
        EndBatchDraw();
        setbkcolor(WHITE);
        cleardevice();
        setfillcolor(BLACK);
        setcolor(BLACK);
        outtextxy(400,300,"½áÊøÀ²£¡");
    }
};

int main()
{
    plance_fight strat;
    strat.run();
    getch();
    return 0;
}
