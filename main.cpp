#include <iostream>
#include <vector>
#include <string>
#include <easyx.h>
#include <graphics.h>
#include <math.h>
#include <time.h>
#include <map>
using namespace std;



class touhou
{
private:

    int record=-250;//    300<record&<700   -250->350          -200<record<200
    float pi=3.14159;
    COORD screen= {1000,800};

public:

    struct button
    {
        COORD button_halve_size;
        COORD core_pos;
        string comment;
        bool highlight=false;
        bool change=false;

        button(COORD _size,COORD Pos,const string& box):
            button_halve_size(_size),core_pos(Pos),comment(box) {}
    };

    bool leave_game=false;

    int get_record()
    {
        return record;
    }

    bool strat_continue=true,game=false;

    static void set_color(int side,int inner)
    {
        switch(side)
        {
        case 0:
        {
            setcolor(RED);
            break;
        }
        case 1:
        {
            setcolor(RGB(255,128,0));
            break;
        }
        case 2:
        {
            setcolor(YELLOW);
            break;
        }
        case 3:
        {
            setcolor(GREEN);
            break;
        }
        case 4:
        {
            setcolor(RGB(0,255,255));
            break;
        }
        case 5:
        {
            setcolor(RGB(0,0,255));
            break;
        }
        case 6:
        {
            setcolor(RGB(128,0,255));
            break;
        }
        case 7:
        {
            setcolor(BLACK);
            break;
        }
        case 8:
        {
            setcolor(WHITE);
            break;
        }
        }
        switch(inner)
        {
        case 0:
        {
            setfillcolor(RED);
            return;
        }
        case 1:
        {
            setfillcolor(RGB(255,128,0));
            return;
        }
        case 2:
        {
            setfillcolor(YELLOW);
            return;
        }
        case 3:
        {
            setfillcolor(GREEN);
            return;
        }
        case 4:
        {
            setfillcolor(RGB(0,255,255));
            return;
        }
        case 5:
        {
            setfillcolor(RGB(0,0,255));
            return;
        }
        case 6:
        {
            setfillcolor(RGB(128,0,255));
            return;
        }
        case 7:
        {
            setfillcolor(BLACK);
            return;
        }
        case 8:
        {
            setfillcolor(WHITE);
            return;
        }
        }
    }

    static void turn_angel(button* test,float angel)
    {
        float after_x=(float)test->button_halve_size.X,
              after_y=(float)test->button_halve_size.Y;
        test->button_halve_size.X=
            (int)((float)after_x*cos(angel))-
            (int)((float)after_y*sin(angel));
        test->button_halve_size.Y=
            (int)((float)after_x*sin(angel))+
            (int)((float)after_y*cos(angel));
    }

    static void change_button(button* test,
                              int halve_size_x=0,int halve_size_y=0,
                              int core_x=0,int core_y=0)
    {
        test->button_halve_size.X+=halve_size_x;
        test->button_halve_size.Y+=halve_size_y;
        test->core_pos.X+=core_x;
        test->core_pos.Y+=core_y;
        return;
    }

    static void draw_button(button* example,int side,int inner,int charather)
    {
        set_color(side,inner);
        fillrectangle( example->core_pos.X - example->button_halve_size.X,
                       example->core_pos.Y - example->button_halve_size.Y,
                       example->core_pos.X + example->button_halve_size.X,
                       example->core_pos.Y + example->button_halve_size.Y );
        if( charather>-1 )
        {
            set_color(charather,charather);
            outtextxy(example->core_pos.X - textwidth( example->comment.c_str() )/2,
                      example->core_pos.Y - textheight( example->comment.c_str() )/2,
                      example->comment.c_str());
        }
    }

    static void clean_button(button* example)
    {
        set_color(8,8);
        fillrectangle( example->core_pos.X - example->button_halve_size.X,
                       example->core_pos.Y - example->button_halve_size.Y,
                       example->core_pos.X + example->button_halve_size.X,
                       example->core_pos.Y + example->button_halve_size.Y );
    }

    static void place_button(button* example,int halve_size_x=0,int halve_size_y=0,
                             int core_x=0,int core_y=0,
                             float angel=0,int side=1,int inner=1,int charather=4)
    {
        clean_button(example);
        change_button(example,halve_size_x,halve_size_y,
                      core_x,core_y);
        turn_angel(example,angel);
        draw_button(example,side,inner,charather);
    }

    static void place_button2(button* example,int halve_size_x=0,int halve_size_y=0,
                              int core_x=0,int core_y=0,
                              float angel=0,int side=1,int inner=1,int charather=4)
    {
        if(example->highlight)
        {
            place_button(example,halve_size_x+5,halve_size_y+5,
                         core_x,core_y,angel,1,1,charather);
            change_button(example,-5,-5);

        }
        else
        {
            place_button(example,halve_size_x+5,halve_size_y+5,
                         core_x,core_y,0,8,8,-1);
            change_button(example,-5,-5);

        }
        clean_button(example);
        change_button(example,halve_size_x,halve_size_y,
                      core_x,core_y);
        turn_angel(example,angel);
        draw_button(example,side,inner,charather);
    }

    void refult_strat(vector<button>* test)
    {
        int x=1;
        while(x<30)
        {
            button topic({200,50}, {500,200},"TouHou Game");
            for(auto& i: *test )
            {
                place_button(&i,0,0,0,-10,0,1,3,6);
            }
            place_button(&topic,5,2,0,0,x*pi*2/300,1,3,6);
            Sleep(50);
            x+=1;
            FlushBatchDraw();
        }
    }

    void show_settings(vector<button>* test)
    {
        bool leave_box=true;
        vector<button> leave=
        {
            {{10,15},{500,475},"the population of the game  :)"},
            {{20,10},{1340,390},"  X  "},
            {{20,10},{record,550},""}
        };
        int x=1;
        while( x<20 )
        {
            x++;
            if(x<10)
            {
                place_button(&leave[0],25,12,0,1,0,4,4,0);
            }
            else
            {
                place_button(&leave[0],0,0,0,0,0,4,4,0);
                place_button(&leave[1],0,0,-60,0,0,1,1,0);
                place_button(&leave[2],0,0,60,0,0,1,1,6);
            }
            place_button(&leave[0],0,0,0,0,0,4,4,0);

            set_color(1,1);
            line(leave[0].core_pos.X-leave[0].button_halve_size.X+60,
                 leave[2].core_pos.Y,
                 leave[0].core_pos.X+leave[0].button_halve_size.X-60,
                 leave[2].core_pos.Y);

            place_button(&leave[1],0,0,0,0,0,1,1,0);
            place_button(&leave[2],0,0,0,0,0,1,1,6);
            FlushBatchDraw();
            Sleep(5);
        }
        ExMessage msg;
        bool rolling=false;
        while( leave_box )
        {
            Sleep(30);
            while( peekmessage(&msg,EX_KEY|EX_MOUSE) )
            {
                if( GetAsyncKeyState(VK_LBUTTON) & 0x8000 )
                {
                    if( abs(msg.x-leave[1].core_pos.X)<=leave[1].button_halve_size.X
                            &&abs(msg.y-leave[1].core_pos.Y)<=leave[1].button_halve_size.Y &&!rolling  )
                    {
                        rolling=false;
                        leave_box=false;
                        for(int i=0; i<(*test).size(); ++i)
                        {
                            (*test)[i].highlight=false;
                            place_button2( &(*test)[i],0,0,0,0,0,1,3,6);
                        }
                        clean_button( &leave[0] );
                    }
                    else if( (abs(msg.x-leave[2].core_pos.X)<=leave[2].button_halve_size.X
                              &&abs(msg.y-leave[2].core_pos.Y)<=leave[2].button_halve_size.Y) || rolling )
                    {
                        rolling=true;
                        if( leave[0].core_pos.X-leave[0].button_halve_size.X+60<=msg.x &&
                                leave[0].core_pos.X+leave[0].button_halve_size.X-60>=msg.x  )
                        {
                            record+=(msg.x-leave[2].core_pos.X);
                            leave[2].core_pos.X=msg.x;
                            place_button(&leave[0],0,0,0,0,0,4,4,0);

                            set_color(1,1);
                            line(leave[0].core_pos.X-leave[0].button_halve_size.X+60,
                                 leave[2].core_pos.Y,
                                 leave[0].core_pos.X+leave[0].button_halve_size.X-60,
                                 leave[2].core_pos.Y);

                            place_button(&leave[1],0,0,0,0,0,1,1,0);
                            place_button(&leave[2],0,0,0,0,0,1,1,6);
                            FlushBatchDraw();
                        }
                    }
                }
                if( msg.message==WM_LBUTTONUP )
                {
                    rolling=false;
                }
            }
        }
    }

    void show_leave(vector<button>* test)
    {
        bool leave_box=true;
        vector<button> leave=
        {
            {{10,15},{500,550},"are you sure to leave the game?"},
            {{20,10},{-300,600},"no..."},
            {{20,10},{1300,600},"yes!"}
        };
        int x=1;
        while( x<20 )
        {
            x++;
            if(x<10)
            {
                place_button(&leave[0],20,5,0,1,0,4,4,0);
            }
            else
            {
                place_button(&leave[0],0,0,0,0,0,4,4,0);
                place_button(&leave[1],0,0,60,0,0,1,1,6);
                place_button(&leave[2],0,0,-60,0,0,1,1,6);
            }
            FlushBatchDraw();
            Sleep(5);
        }
        ExMessage msg;
        while( leave_box )
        {
            Sleep(30);
            while( peekmessage(&msg,EX_KEY|EX_MOUSE) )
            {
                if( msg.message==WM_LBUTTONDOWN )
                {
                    if( abs(msg.x-leave[1].core_pos.X)<=leave[1].button_halve_size.X
                            &&abs(msg.y-leave[1].core_pos.Y)<=leave[1].button_halve_size.Y )
                    {
                        leave_box=false;
                        for(int i=0; i<(*test).size(); ++i)
                        {
                            (*test)[i].highlight=false;
                            place_button2( &(*test)[i],0,0,0,0,0,1,3,6);
                        }
                        clean_button( &leave[0] );
                    }
                    else if(abs(msg.x-leave[2].core_pos.X)<=leave[2].button_halve_size.X
                            &&abs(msg.y-leave[2].core_pos.Y)<=leave[2].button_halve_size.Y)
                    {
                        leave_game=true;
                        leave_box=false;
                        strat_continue=false;
                        break;
                    }
                }
            }
        }
    }

    void buttons_reflect(vector<button>* test)
    {
        if( (*test)[0].highlight )
        {
            strat_continue=false;
            game=true;
        }
        if( (*test)[1].highlight )
        {
            show_settings(test);
        }
        if( (*test)[2].highlight )
        {
            show_leave(test);
        }
    }

    void strat()
    {
        vector<button> buttons=
        {
            {{80,80},{200,1000},"strat"},
            {{80,80},{500,1000},"settings"},
            {{80,80},{800,1000},"leave"}
        };

        refult_strat( &buttons );
        strat_continue=true;

        ExMessage msg;
        while(strat_continue)
        {
            Sleep(30);
            while( peekmessage(&msg,EX_KEY|EX_MOUSE) )
            {
                if( GetAsyncKeyState(VK_LBUTTON)& 0x8000 )
                {
                    for(int i=0; i<buttons.size(); ++i)
                    {
                        if( abs(msg.x-buttons[i].core_pos.X)<=buttons[i].button_halve_size.X
                                &&abs(msg.y-buttons[i].core_pos.Y)<=buttons[i].button_halve_size.Y )
                        {
                            buttons[i].highlight=true;
                            buttons[i].change=true;
                        }
                        else
                        {
                            if(buttons[i].highlight)
                            {
                                buttons[i].change=true;
                            }
                            buttons[i].highlight=false;
                        }
                        if(buttons[i].change)
                        {
                            place_button2(&buttons[i],0,0,0,0,0,1,3,6);
                            buttons[i].change=false;
                        }
                    }
                    for(int i=0; i<buttons.size(); ++i)
                    {
                        if( buttons[i].highlight )
                        {
                            FlushBatchDraw();
                            buttons_reflect(&buttons);
                            FlushBatchDraw();
                            break;
                        }
                    }
                }
            }
        }
    }

};

class cooking_screen
{
public:

    map< pair<string,int>,vector<string> > menu= {{ {"ba'mu'man",4},{"ba'mu'man"}},
        { {"fan'tuan",1},{"hai'tai"}},
        { {"jiao'zi",0},{"mian'fen"}},
        { {"zha'tu'dou",3},{"tu'dou"}},
        { {"si'kang'bin",2},{"mian'fen","huang'you"}}
    };

    vector< vector< string > > ingredients= {{"ba'mu'man","zun'yv"},
        {"zhu'rou","niu'rou"},
        {"hai'tai","tu'dou"},
        {"ji'dan","mian'fen"},
        {"huang'you"},
    };

    string food="";
    int chosen_item=-1;
    bool making=false;
    bool stoping=false;
    bool chose=false;
    bool stop=false;
    bool rolling=false;
    bool mouse_click=true;

    int true_y=(roll.core_pos.Y-250);

    struct button
    {
        int shape;
        int redius;
        COORD core_pos;
        COORD halve_length;
        string box;

        button(COORD core):
            shape(1),redius(10),core_pos(core) {}

        button(COORD core,COORD length):
            shape(0),core_pos(core),halve_length(length) {}

        button(COORD core,COORD length,const string& test):
            shape(0),core_pos(core),halve_length(length),box(test) {}
    };

    button screen= {{500,400},{325,225}};
    button close= { {810,185},{10,10},"X" };
    button roll= {{775,250}};
    button items= {{585,425},{140,200}};

    vector<button> ready_cook= {{{290,300},{75,25},""},
        {{290,360},{75,25},""},
        {{290,420},{75,25},""},
        {{290,480},{75,25},""},
        {{290,540},{75,25},""},
    };

    vector<button> chosen_ingredients= {{{475,590},{25,25},""},
        {{530,590},{25,25},""},
        {{585,590},{25,25},""},
        {{640,590},{25,25},""},
        {{695,590},{25,25},""},
    };

    vector<int> keys= {VK_SPACE,VK_ESCAPE,'L','A','D','W','S',VK_UP,VK_DOWN,VK_LEFT,VK_RIGHT};

    map<int,std::pair<bool,bool>> key_box= {{VK_SPACE,{false,false}},
        {VK_ESCAPE,{false,false}},
        {'L',{false,false}},
        {'W',{false,false}},
        {'S',{false,false}},
        {'A',{false,false}},
        {'D',{false,false}}
    };

    ExMessage msg;

    int get_small(int num1,int num2)
    {
        if( num1>num2 )
        {
            return num2;
        }
        else
        {
            return num1;
        }
    }

    int get_big(int num1,int num2)
    {
        if( num1>=num2 )
        {
            return num1;
        }
        else
        {
            return num2;
        }
    }

    void add_key()
    {
        key_box.clear();
        for(const auto& i:keys)
        {
            key_box[i]= {false,false};
        }
    }

    bool key_instant_reflect(int num)//只读取一次的按键反馈
    {
        key_box[num].first=( GetAsyncKeyState(num)&0x8000 );
        if( key_box[num].first && !key_box[num].second )
        {
            key_box[num].second=key_box[num].first;
            return true;
        }
        else
        {
            key_box[num].second=key_box[num].first;
            return false;
        }
    }

    bool inside_button( button* test )
    {
        if( test->shape==0 )
        {
            if( abs(msg.x-test->core_pos.X)<=test->halve_length.X &&
                    abs(msg.y-test->core_pos.Y)<=test->halve_length.Y )
            {
                return true;
            }
            else
            {
                return false;
            }
        }
        else if( test->shape==1 )
        {
            if( ( (msg.x-test->core_pos.X)*(msg.x-test->core_pos.X)+
                    (msg.y-test->core_pos.Y)*(msg.y-test->core_pos.Y) )
                    <= test->redius*test->redius )
            {
                return true;
            }
            else
            {
                return false;
            }
        }
    }

    void set_color(int side,int inner)
    {
        switch(side)
        {
        case 0:
        {
            setcolor(RED);
            break;
        }
        case 1:
        {
            setcolor(RGB(255,128,0));
            break;
        }
        case 2:
        {
            setcolor(YELLOW);
            break;
        }
        case 3:
        {
            setcolor(GREEN);
            break;
        }
        case 4:
        {
            setcolor(RGB(0,255,255));
            break;
        }
        case 5:
        {
            setcolor(RGB(0,0,255));
            break;
        }
        case 6:
        {
            setcolor(RGB(128,0,255));
            break;
        }
        case 7:
        {
            setcolor(BLACK);
            break;
        }
        case 8:
        {
            setcolor(WHITE);
            break;
        }
        }
        switch(inner)
        {
        case 0:
        {
            setfillcolor(RED);
            return;
        }
        case 1:
        {
            setfillcolor(RGB(255,128,0));
            return;
        }
        case 2:
        {
            setfillcolor(YELLOW);
            return;
        }
        case 3:
        {
            setfillcolor(GREEN);
            return;
        }
        case 4:
        {
            setfillcolor(RGB(0,255,255));
            return;
        }
        case 5:
        {
            setfillcolor(RGB(0,0,255));
            return;
        }
        case 6:
        {
            setfillcolor(RGB(128,0,255));
            return;
        }
        case 7:
        {
            setfillcolor(BLACK);
            return;
        }
        case 8:
        {
            setfillcolor(WHITE);
            return;
        }
        }
    }

    void show_screen()
    {
        setcolor(BROWN);
        setfillcolor(BROWN);
        fillrectangle( screen.core_pos.X-screen.halve_length.X,
                       screen.core_pos.Y-screen.halve_length.Y,
                       screen.core_pos.X+screen.halve_length.X,
                       screen.core_pos.Y+screen.halve_length.Y );
    }

    void set_button(int shape, int side,int inner, button* test,int char_color,bool highlight )
    {
        if( shape==0 )
        {
            set_color(side,inner);
            fillrectangle( test->core_pos.X-test->halve_length.X,
                           test->core_pos.Y-test->halve_length.Y,
                           test->core_pos.X+test->halve_length.X,
                           test->core_pos.Y+test->halve_length.Y );
            if( char_color>-1 )
            {
                set_color(char_color,char_color);
                outtextxy(test->core_pos.X-textwidth(test->box.c_str())/2,
                          test->core_pos.Y-textheight(test->box.c_str())/2,test->box.c_str());
            }
        }
        else if(shape==1)
        {
            set_color(side,inner);
            fillcircle(test->core_pos.X,test->core_pos.Y,10);
        }
    }

    void set_button( int left,int up,int right,int down,int char_color,bool highlight )
    {
        fillrectangle( left,up,right,down );
        /*if( char_color>-1 )
        {
            set_color(char_color,char_color);
            outtextxy((left+right)/2-textwidth(test->box.c_str())/2,
                        (up+down)/2-textheight(test->box.c_str())/2,test->box.c_str());
        }*/
    }

    void add_ready_food()
    {
        for( int i=0; i<ready_cook.size(); ++i )
        {
            ready_cook[i].box="";
        }

        string test;
        bool stop_add=false;
        for( int i=0; i<chosen_ingredients.size(); ++i )
        {
            test+=chosen_ingredients[i].box;
        }
        for( const auto& ch:menu )
        {
            if( ch.first.second==chosen_item )
            {
                for( const auto& in:ch.second )
                {
                    if( test.find(in)==string::npos )
                    {
                        stop_add=true;
                        break;
                    }
                }
                if( !stop_add )
                {
                    for( int i=0; i<ready_cook.size(); ++i )
                    {
                        if( ready_cook[i].box.empty() )
                        {
                            ready_cook[i].box=ch.first.first;
                            break;
                        }
                    }
                }
            }
        }
    }

    void button_reflect()
    {
        if(  GetAsyncKeyState(VK_LBUTTON)&0x8000 )
        {
            if(  !rolling && mouse_click  && inside_button(&close) )
            {
                for(int i=0; i<chosen_ingredients.size(); ++i)
                {
                    chosen_ingredients[i].box="";
                    ready_cook[i].box="";
                }
                mouse_click=false;
                stop=true;
                return;
            }
            else if( !rolling && mouse_click  && inside_button(&items) )
            {
                if(msg.y<=550)
                {
                    mouse_click=false;
                    int x=(msg.x-450)/55;
                    int y=(msg.y-235+true_y)/55;
                    if( x<ingredients.size() )
                    {
                        if( y<ingredients[x].size() )
                        {
                            for(int i=0; i<chosen_ingredients.size(); ++i)
                            {
                                if( chosen_ingredients[i].box.empty() )
                                {
                                    chosen_ingredients[i].box=ingredients[x][y];
                                    add_ready_food();
                                    break;
                                }
                            }
                        }
                    }
                }
                else
                {
                    mouse_click=false;
                    int x=(msg.x-450)/55;
                    if( !chosen_ingredients[x].box.empty() )
                    {
                        chosen_ingredients[x].box.clear();
                        add_ready_food();
                    }
                }
            }
            else if( rolling || inside_button(&roll) )
            {
                set_button(1,8,8,&roll,-1,false);

                if( 250<=msg.y && msg.y<=550 )
                {
                    roll.core_pos.Y=msg.y;
                }

                set_button(1,1,1,&roll,-1,false);
                rolling=true;
            }
            for( int i=0; i<ready_cook.size(); ++i )
            {
                if( !rolling && mouse_click  && inside_button( &ready_cook[i] ) )
                {
                    food=ready_cook[i].box;
                    for(int i=0; i<chosen_ingredients.size(); ++i)
                    {
                        chosen_ingredients[i].box="";
                        ready_cook[i].box="";
                    }
                    mouse_click=false;
                    stop=true;
                    return;
                }
            }
        }
        else if( msg.message==WM_LBUTTONUP )
        {
            mouse_click=true;
            rolling=false;
        }
    }

    void show_button()
    {
        true_y=(roll.core_pos.Y-250);
        show_screen();
        set_color(7,7);
        line(775,550,775,250);
        set_button(0,1,1,&close,7,false);
        set_button(1,1,1,&roll,-1,false);
        set_button(0,1,1,&items,-1,false);

        set_color(3,3);//滑动区域
        for( int i=0; i<11; ++i )
        {
            for(int ii=0; ii<5; ++ii)
            {
                if( 235+i*55-true_y<=550 && 225<=285+i*55-true_y )
                {
                    set_button(450+ii*55,get_big(225,235+i*55-true_y),
                               500+ii*55,get_small(550,285+i*55-true_y),-1,false);
                    if( ii<ingredients.size() && 250+i*55-true_y<=550 && 250+i*55-true_y>=225 )
                    {
                        if( i<ingredients[ii].size() )
                        {
                            outtextxy( 475+ii*55-textwidth(ingredients[ii][i].c_str())/2,
                                       250+i*55-true_y,ingredients[ii][i].c_str() );
                        }
                    }
                }
            }
        }

        for(int i=0; i<5; ++i)
        {
            set_button( 0,2,2,&chosen_ingredients[i],7,false );
            set_button( 0,2,2,&ready_cook[i],7,false );
        }
        FlushBatchDraw();

    }

    void cooking_continue(int num)
    {
        chosen_item=num;
        Sleep(15);
        while( peekmessage(&msg,EX_MOUSE) )
        {
            button_reflect();
            if(stop)
            {
                return;
            }
        }
        if( GetAsyncKeyState(VK_DOWN)&0x8000 )
        {
            roll.core_pos.Y+=get_small(10,550-roll.core_pos.Y);
        }
        if( GetAsyncKeyState(VK_UP)&0x8000 )
        {
            roll.core_pos.Y-=get_small(10,roll.core_pos.Y-250);
        }

        if(GetAsyncKeyState(VK_SPACE)&0x8000)
        {
            making=true;
            return;
        }
        if( key_instant_reflect('L'))
        {
            mouse_click=false;
            stop=true;
            return;
        }
        if( key_instant_reflect(VK_ESCAPE) )
        {
            mouse_click=false;
            stoping=true;
            return;
        }
        show_button();
    }

    void refault()
    {
        initgraph(1000,800);
        setbkcolor(WHITE);
        setcolor(WHITE);
        setfillcolor(WHITE);
        cleardevice();
        BeginBatchDraw();
    }
};

class business
{
private:
    int total=0;
    int times=0;
    float record=1;
    int chosen=0;
    int chosen_item=0;

    bool moveing=true;
    bool sending=false;
    bool cooking=false;
    bool throwing=false;
    bool stoping=false;

    COORD clock= { 850,20 };
    COORD player= {500,500};
    COORD strat_point= {1100,800};
    COORD table_center= {750,200};

    touhou::button end_menu{{10,5},{500,400},""};
    touhou::button end_button{{50,30},{500,500},"ok"};

    map< string,vector<string> > menu= {{"ba'mu'man",{"ba'mu'man"}},
        {"fan'tuan",{"hai'tai"}},
        {"jiao'zi",{"mian'fen"}},
        {"zha'tu'dou",{"tu'dou"}},
        {"si'kang'bin",{"mian'fen","huang'you"}}
    };


    struct flying_item
    {
        int number;
        float item_PosX;
        float item_PosY;
        string food;
        float v_x;
        float v_y;
        int times1=0;
        int times2=0;

        flying_item( float Posx,float Posy,float v_x_,float v_y_,int num,int time1,int time2,string& food_name ):
            item_PosX(Posx),item_PosY(Posy),v_x(v_x_),v_y(v_y_),number(num),times1(time1),times2(time2)
            ,food(food_name) {}
    };

    struct item
    {
        string name;
        bool get=false;

        item(string& str):name(str) {}
    };

    struct customer
    {
        COORD Pos= {1100,600};
        COORD target;
        vector<int> like;
        vector<int> dislike;
        string food;
        int point=-1;
        int progress=0;
        bool sitting=false;
        bool waiting=false;
        bool highlight=false;
    };

    struct bell
    {
        string food;
        int num;
        COORD target;
        COORD Pos= {500,825};

        bell( string& food_name,int number,COORD point_num ):food(food_name),num(number),
            target(point_num) {}
    };

    struct chair
    {
        COORD Pos;
        int number;
        string food="";
        bool highlight=false;
        bool waitting=false;
        bool sending=false;


        chair(COORD box,int number_num,bool yes_or_no):
            Pos(box),number(number_num),highlight(yes_or_no) {}
    };

    struct cook_tool
    {
        COORD Pos;
        string food="";//aa*10^8+bb*10^6+cc*10^4+dd*10^2+ee*10^0
        int progress=0;
        bool cooking=false;
        bool highlight=false;
    };

    vector<cook_tool> cook_tools=
    {
        {550,200},
        {650,200},
        {750,200},
        {850,200},
        {950,200}
    };

    vector<chair> chairs=
    {
        {{130,150},0,false},
        {{130,350},1,false},
        {{300,150},2,false},
        {{300,350},3,false}
    };

    vector<flying_item> flying_items;

    vector<int> points= {3,2,1,0};

    vector<customer> customers;

    vector<bell> bells;

    vector<item> items= {};

    vector<int> keys= {VK_SPACE,VK_ESCAPE,'L','A','D','W','S',VK_UP,VK_DOWN,VK_LEFT,VK_RIGHT};

    vector<touhou::button> leave=
    {
        {{150,50},{500,400},"do you want to leave the game?"},
        {{20,10},{400,425},"no"},
        {{20,10},{600,425},"yes"}
    };

    vector<touhou::button> items_buttons= {{{35,40},{655,760},""}, //620+i*90,725,690+i*90,800
        {{35,40},{745,760},""}
    };

    vector<touhou::button> send_buttons=
    {
        {{160,80},{500,500}, "" },
        {{60,60},{430,495},""},
        {{60,60},{570,495},""}
    };

    int waiting_sum=0;

    map<int,std::pair<bool,bool>> key_box;

public:

    cooking_screen cook_system;

    bool leave_game=false;

    void add_key()
    {
        key_box.clear();
        for(const auto& i:keys)
        {
            key_box[i]= {false,false};
        }
    }

    bool key_instant_reflect(int num)//只读取一次的按键反馈
    {
        key_box[num].first=( GetAsyncKeyState(num)&0x8000 );
        if( key_box[num].first && !key_box[num].second )
        {
            key_box[num].second=key_box[num].first;
            return true;
        }
        else
        {
            key_box[num].second=key_box[num].first;
            return false;
        }
    }

    void get_record(int num)
    {
        record=(num*1.0+400.0)/250;
    }

    void set_color(int side,int inner)
    {
        switch(side)
        {
        case 0:
        {
            setcolor(RED);
            break;
        }
        case 1:
        {
            setcolor(RGB(255,128,0));
            break;
        }
        case 2:
        {
            setcolor(YELLOW);
            break;
        }
        case 3:
        {
            setcolor(GREEN);
            break;
        }
        case 4:
        {
            setcolor(RGB(0,255,255));
            break;
        }
        case 5:
        {
            setcolor(RGB(0,0,255));
            break;
        }
        case 6:
        {
            setcolor(RGB(128,0,255));
            break;
        }
        case 7:
        {
            setcolor(BLACK);
            break;
        }
        case 8:
        {
            setcolor(WHITE);
            break;
        }
        }
        switch(inner)
        {
        case 0:
        {
            setfillcolor(RED);
            return;
        }
        case 1:
        {
            setfillcolor(RGB(255,128,0));
            return;
        }
        case 2:
        {
            setfillcolor(YELLOW);
            return;
        }
        case 3:
        {
            setfillcolor(GREEN);
            return;
        }
        case 4:
        {
            setfillcolor(RGB(0,255,255));
            return;
        }
        case 5:
        {
            setfillcolor(RGB(0,0,255));
            return;
        }
        case 6:
        {
            setfillcolor(RGB(128,0,255));
            return;
        }
        case 7:
        {
            setfillcolor(BLACK);
            return;
        }
        case 8:
        {
            setfillcolor(WHITE);
            return;
        }
        }
    }

    int get_small(int num1,int num2)
    {
        if( num1>num2 )
        {
            return num2;
        }
        else
        {
            return num1;
        }
    }

    COORD get_line_pos( int point )
    {
        int lines=point/5,cor=0;
        if( (point%10)>4 )
        {
            cor=720-80*(point%10);
        }
        else
        {
            cor=80*(point%10);
        }
        return {600+cor,400+80*lines};
    }

    void add( customer* test,bool dis,int kinds )
    {
        if( dis )
        {
            test->dislike.push_back(kinds);
            return;
        }
        else
        {
            test->like.push_back(kinds);
            return;
        }
    }

    void clean_customer(int i)
    {
        set_color(8,8);
        fillcircle( (customers.rbegin()+i)->Pos.X,(customers.rbegin()+i)->Pos.Y,25 );
        if( (customers.rbegin()+i)->progress==-100 )
        {
            set_color(8,8);
            fillrectangle( (customers.rbegin()+i)->Pos.X-10,
                           (customers.rbegin()+i)->Pos.Y-45,
                           (customers.rbegin()+i)->Pos.X-10+textwidth("I can't wait anymore..."),
                           (customers.rbegin()+i)->Pos.Y-45+textheight("I can't wait anymore...") );
        }
        else if( (customers.rbegin()+i)->progress==-666 )
        {
            set_color(8,8);
            fillrectangle( (customers.rbegin()+i)->Pos.X-10,
                           (customers.rbegin()+i)->Pos.Y-45,
                           (customers.rbegin()+i)->Pos.X-10+textwidth("I just want to have a meal..."),
                           (customers.rbegin()+i)->Pos.Y-45+textheight("I just want to have a meal...") );
        }
    }

    void customer_move()
    {
        int length=1;
        for(int i=0; i<customers.size(); ++i)
        {
            if( (customers.rbegin()+i)->waiting )//等待ing
            {
                if( points.size()>0 )
                {
                    waiting_sum--;
                    (customers.rbegin()+i)->waiting=false;
                    (customers.rbegin()+i)->sitting=false;
                    (customers.rbegin()+i)->point=*(points.rbegin());
                    (customers.rbegin()+i)->target=chairs[(customers.rbegin()+i)->point].Pos;
                    points.pop_back();
                    continue;

                }
                else if( length==1 )
                {
                    length=((customers.rbegin()+i)->point+2);
                    //调整队伍
                }
                if( length<0 )
                {
                    (customers.rbegin()+i)->point-=length;
                    (customers.rbegin()+i)->target=get_line_pos( -(customers.rbegin()+i)->point-2 );
                    (customers.rbegin()+i)->sitting=false;
                }

                else if( !(customers.rbegin()+i)->sitting )
                {
                    if( (customers.rbegin()+i)->Pos.X > (customers.rbegin()+i)->target.X )
                    {
                        clean_customer(i);
                        (customers.rbegin()+i)->Pos.X-=get_small( (customers.rbegin()+i)->Pos.X-(customers.rbegin()+i)->target.X,10 );
                        continue;
                    }
                    if( (customers.rbegin()+i)->Pos.X<(customers.rbegin()+i)->target.X )
                    {
                        clean_customer(i);
                        (customers.rbegin()+i)->Pos.X+=get_small( (customers.rbegin()+i)->target.X-(customers.rbegin()+i)->Pos.X,10 );
                        continue;
                    }
                    if( (customers.rbegin()+i)->Pos.Y > (customers.rbegin()+i)->target.Y )
                    {
                        clean_customer(i);
                        (customers.rbegin()+i)->Pos.Y -= get_small( (customers.rbegin()+i)->Pos.Y-(customers.rbegin()+i)->target.Y,10 );
                        continue;
                    }
                    if( (customers.rbegin()+i)->Pos.Y < (customers.rbegin()+i)->target.Y )
                    {
                        clean_customer(i);
                        (customers.rbegin()+i)->Pos.Y+=get_small((customers.rbegin()+i)->target.Y-(customers.rbegin()+i)->Pos.Y,10 );
                        continue;
                    }
                    (customers.rbegin()+i)->sitting=true;
                }
                else
                {
                    continue;
                }
            }
            else//不在等待状态
            {
                if( (customers.rbegin()+i)->point==-1 )//还没有编号
                {
                    if( points.size()<1 )//分配排队
                    {
                        auto pos=get_line_pos( waiting_sum );
                        (customers.rbegin()+i)->target.X=pos.X;
                        (customers.rbegin()+i)->target.Y=pos.Y;
                        waiting_sum++;
                        (customers.rbegin()+i)->waiting=true;
                        (customers.rbegin()+i)->point-=waiting_sum;
                        continue;
                    }
                    else//分配桌子
                    {
                        (customers.rbegin()+i)->point=*(points.rbegin());
                        (customers.rbegin()+i)->target=chairs[ (customers.rbegin()+i)->point ].Pos;
                        points.pop_back();
                        continue;
                    }
                }
                else
                {
                    if( (customers.rbegin()+i)->sitting )//餐桌等待
                    {
                        (customers.rbegin()+i)->progress+=1;
                        if( !( customers.rbegin()+i)->highlight && (customers.rbegin()+i)->progress >50 )
                        {
                            string box;
                            int test=rand()%menu.size(),sum=0;
                            chairs[ ( customers.rbegin()+i)->point ].sending=false;
                            for(const auto& ch:menu)
                            {
                                if( sum++==test )
                                {
                                    box=ch.first;
                                    ( customers.rbegin()+i)->food=ch.first;
                                    break;
                                }
                            }
                            COORD target= { (( customers.rbegin()+i)->point*100+100),700};
                            bells.emplace_back( box, (customers.rbegin()+i)->point,target  );

                            ( customers.rbegin()+i)->highlight=true;

                            chairs[( customers.rbegin()+i)->point].waitting=true;
                        }
                        else if( ( customers.rbegin()+i)->highlight )
                        {
                            if( chairs[( customers.rbegin()+i)->point].waitting && chairs[(customers.rbegin()+i)->point].food.compare("")!=0 )
                            {
                                (customers.rbegin()+i)->progress=350;

                                chairs[( customers.rbegin()+i)->point].waitting=false;

                                if( chairs[(customers.rbegin()+i)->point].food.compare
                                        ( (customers.rbegin()+i)->food) ==0 )
                                {
                                    total+=100;
                                }
                                else
                                {
                                    total+=50;
                                }

                                set_color(8,8);
                                fillrectangle( (customers.rbegin()+i)->Pos.X-15,(customers.rbegin()+i)->Pos.Y+30,
                                               (customers.rbegin()+i)->Pos.X+15,(customers.rbegin()+i)->Pos.Y+35);
                            }
                            else if( !chairs[( customers.rbegin()+i)->point].waitting && (customers.rbegin()+i)->progress>=50 )
                            {
                                (customers.rbegin()+i)->progress-=3;
                            }
                            else if( !chairs[( customers.rbegin()+i)->point].waitting && (customers.rbegin()+i)->progress<50 )
                            {
                                set_color(8,8);
                                fillrectangle( chairs[(customers.rbegin()+i)->point].Pos.X-10,
                                               chairs[(customers.rbegin()+i)->point].Pos.Y-45,
                                               chairs[(customers.rbegin()+i)->point].Pos.X-10+textwidth("Never had I ordered this recipe..."),
                                               chairs[(customers.rbegin()+i)->point].Pos.Y-45+textheight("Never had I ordered this recipe...") );

                                set_color(8,8);
                                fillrectangle( chairs[(customers.rbegin()+i)->point].Pos.X-textwidth(chairs[(customers.rbegin()+i)->point].food.c_str())/2,
                                               chairs[(customers.rbegin()+i)->point].Pos.Y+40-textheight(chairs[(customers.rbegin()+i)->point].food.c_str())/2,
                                               chairs[(customers.rbegin()+i)->point].Pos.X+textwidth(chairs[(customers.rbegin()+i)->point].food.c_str())/2,
                                               chairs[(customers.rbegin()+i)->point].Pos.Y+40+textheight(chairs[(customers.rbegin()+i)->point].food.c_str())/2);

                                chairs[(customers.rbegin()+i)->point].food=("");
                                chairs[( customers.rbegin()+i)->point].waitting=false;
                                ( customers.rbegin()+i)->highlight=false;
                                (customers.rbegin()+i)->sitting=false;
                                (customers.rbegin()+i)->progress=0;
                                points.push_back((customers.rbegin()+i)->point);

                                (customers.rbegin()+i)->target= {1300,600};
                                for( auto& ii:bells )
                                {
                                    if( (customers.rbegin()+i)->point==ii.num )
                                    {
                                        ii.target.Y=1000;
                                    }
                                }//吃完走了
                            }
                            else if( (customers.rbegin()+i)->progress>1550 )
                            {
                                (customers.rbegin()+i)->sitting=false;
                                (customers.rbegin()+i)->progress=-100;
                                points.push_back((customers.rbegin()+i)->point);

                                (customers.rbegin()+i)->target= {1300,600};
                                for( auto& ii:bells )
                                {
                                    if( (customers.rbegin()+i)->point==ii.num )
                                    {
                                        ii.target.Y=1000;
                                    }
                                }//抱怨餐饮不及时
                            }
                        }//等吃饭
                    }
                    else
                    {
                        if( (customers.rbegin()+i)->Pos.X>1200 )
                        {
                            customers.erase( customers.begin()+customers.size()-1-i );
                            continue;
                        }

                        if( (customers.rbegin()+i)->Pos.X > ((customers.rbegin()+i)->target.X+60) )
                        {
                            clean_customer(i);
                            (customers.rbegin()+i)->Pos.X-=get_small( (customers.rbegin()+i)->Pos.X-((customers.rbegin()+i)->target.X+60),10 );
                            continue;
                        }

                        if( (customers.rbegin()+i)->Pos.Y > (customers.rbegin()+i)->target.Y )
                        {
                            clean_customer(i);
                            (customers.rbegin()+i)->Pos.Y -= get_small( (customers.rbegin()+i)->Pos.Y-(customers.rbegin()+i)->target.Y,10 );
                            continue;
                        }
                        if( (customers.rbegin()+i)->Pos.Y < (customers.rbegin()+i)->target.Y )
                        {
                            clean_customer(i);
                            (customers.rbegin()+i)->Pos.Y+=get_small( (customers.rbegin()+i)->target.Y - (customers.rbegin()+i)->Pos.Y,10 );
                            continue;
                        }
                        if( (customers.rbegin()+i)->Pos.X < ( customers.rbegin()+i)->target.X )
                        {
                            clean_customer(i);
                            (customers.rbegin()+i)->Pos.X+=get_small( (customers.rbegin()+i)->target.X-(customers.rbegin()+i)->Pos.X,10 );
                            continue;
                        }

                        (customers.rbegin()+i)->sitting=true;
                    }
                }
            }
        }
    }

    void flying_items_move()
    {
        for(int i=0; i<flying_items.size(); ++i)
        {
            set_color(8,8);
            circle((int)(flying_items.rbegin()+i)->item_PosX,(int)(flying_items.rbegin()+i)->item_PosY,3);
            if( (flying_items.rbegin()+i)->times1>0 )
            {
                (flying_items.rbegin()+i)->times1--;
                (flying_items.rbegin()+i)->item_PosX-=(flying_items.rbegin()+i)->v_x*0.165;
                (flying_items.rbegin()+i)->v_y-=50*0.16;
                (flying_items.rbegin()+i)->item_PosY-=(flying_items.rbegin()+i)->v_y*0.16;
                set_color(7,7);
                circle((int)(flying_items.rbegin()+i)->item_PosX,(int)(flying_items.rbegin()+i)->item_PosY,3);
            }
            else if( (flying_items.rbegin()+i)->times2>0 )
            {
                (flying_items.rbegin()+i)->times2--;
                (flying_items.rbegin()+i)->item_PosX-=(flying_items.rbegin()+i)->v_x*0.165;
                (flying_items.rbegin()+i)->v_y+=50*0.16;
                (flying_items.rbegin()+i)->item_PosY+=(flying_items.rbegin()+i)->v_y*0.16;
                set_color(7,7);
                circle((int)(flying_items.rbegin()+i)->item_PosX,(int)(flying_items.rbegin()+i)->item_PosY,3);
            }
            else
            {
                chairs[(flying_items.rbegin()+i)->number].food=(flying_items.rbegin()+i)->food;
                flying_items.erase( flying_items.end()-i-1 );
                i--;
            }
        }
    }

    void draw_customer()
    {
        for(int i=0; i<customers.size(); ++i)
        {
            if((customers.rbegin()+i)->highlight)
            {
                set_color(0,0);
                fillcircle( (customers.rbegin()+i)->Pos.X,(customers.rbegin()+i)->Pos.Y,25 );
            }
            else
            {
                set_color(1,1);
                fillcircle( (customers.rbegin()+i)->Pos.X,(customers.rbegin()+i)->Pos.Y,25 );
            }
            if( chairs[(customers.rbegin()+i)->point].waitting &&(customers.rbegin()+i)->progress>50 )
            {
                int change=( (customers.rbegin()+i)->progress-50)/50;
                set_color(7,7);
                fillrectangle( (customers.rbegin()+i)->Pos.X-15,(customers.rbegin()+i)->Pos.Y+30,
                               (customers.rbegin()+i)->Pos.X+15,(customers.rbegin()+i)->Pos.Y+35);
                set_color(1,1);
                fillrectangle( (customers.rbegin()+i)->Pos.X-15,(customers.rbegin()+i)->Pos.Y+30,
                               (customers.rbegin()+i)->Pos.X+15-change,(customers.rbegin()+i)->Pos.Y+35);
            }
            if( ( customers.rbegin()+i)->highlight && !chairs[( customers.rbegin()+i)->point].waitting && (customers.rbegin()+i)->progress>=50 )
            {
                if( chairs[(customers.rbegin()+i)->point].food.compare
                        ( (customers.rbegin()+i)->food) ==0 )
                {
                    outtextxy( chairs[(customers.rbegin()+i)->point].Pos.X-10,
                               chairs[(customers.rbegin()+i)->point].Pos.Y-45,
                               "this is the one I need!" );
                }
                else
                {
                    outtextxy( chairs[(customers.rbegin()+i)->point].Pos.X-10,
                               chairs[(customers.rbegin()+i)->point].Pos.Y-45,
                               "Never had I ordered this recipe..." );
                }
            }

            if( (customers.rbegin()+i)->progress==-100 )
            {
                set_color(7,7);
                outtextxy( (customers.rbegin()+i)->Pos.X-10,
                           (customers.rbegin()+i)->Pos.Y-45,
                           "I can't wait anymore..." );
            }
            else if( (customers.rbegin()+i)->progress==-666 )
            {

                set_color(7,7);
                outtextxy( (customers.rbegin()+i)->Pos.X-10,
                           (customers.rbegin()+i)->Pos.Y-45,
                           "I just want to have a meal..." );
            }
        }
    }

    void move_bells()
    {
        for(int i=0; i<bells.size(); ++i)
        {
            set_color(8,8);
            fillrectangle( (bells.rbegin()+i)->Pos.X-40,(bells.rbegin()+i)->Pos.Y-34,
                           (bells.rbegin()+i)->Pos.X+40,(bells.rbegin()+i)->Pos.Y+100);

            if( (bells.rbegin()+i)->Pos.Y >= 900 )
            {
                bells.erase(bells.end()-1-i);
                continue;
            }

            if( (bells.rbegin()+i)->Pos.Y > (bells.rbegin()+i)->target.Y )
            {
                (bells.rbegin()+i)->Pos.Y -= get_small((bells.rbegin()+i)->Pos.Y-(bells.rbegin()+i)->target.Y, 25);
            }
            else if( (bells.rbegin()+i)->Pos.X > (bells.rbegin()+i)->target.X )
            {
                (bells.rbegin()+i)->Pos.X -= get_small( (bells.rbegin()+i)->Pos.X-(bells.rbegin()+i)->target.X, 25);
            }
            else if( (bells.rbegin()+i)->Pos.Y < (bells.rbegin()+i)->target.Y )
            {
                (bells.rbegin()+i)->Pos.Y += get_small((bells.rbegin()+i)->target.Y-(bells.rbegin()+i)->Pos.Y, 50);
            }
        }
    }

    void show_bells()
    {
        for(int i=0; i<bells.size(); ++i)
        {
            set_color(7,8);
            fillrectangle( (bells.rbegin()+i)->Pos.X-40,(bells.rbegin()+i)->Pos.Y-24,
                           (bells.rbegin()+i)->Pos.X+40,(bells.rbegin()+i)->Pos.Y+100);
            string box( "number "+to_string( (bells.rbegin()+i)->num ) );
            outtextxy( (bells.rbegin()+i)->Pos.X-textwidth(box.c_str())/2,
                       (bells.rbegin()+i)->Pos.Y-textheight(box.c_str())/2, box.c_str() );
            fillrectangle( (bells.rbegin()+i)->Pos.X-5,(bells.rbegin()+i)->Pos.Y-34,
                           (bells.rbegin()+i)->Pos.X+5,(bells.rbegin()+i)->Pos.Y-14);
            box=(bells.rbegin()+i)->food;
            outtextxy( (bells.rbegin()+i)->Pos.X-textwidth(box.c_str())/2,
                       (bells.rbegin()+i)->Pos.Y+30-textheight(box.c_str())/2, box.c_str() );
        }
        set_color(7,7);
        line(0,666,450,666);
    }

    int player_chosen()
    {
        for(int i=0; i<chairs.size(); ++i)
        {
            if( abs(chairs[i].Pos.Y-player.Y)<70 && abs(chairs[i].Pos.X-player.X)<70 )
            {
                chairs[i].highlight=true;
                int test=i;
                for( int ii=i+1; ii<chairs.size(); ++ii )
                {
                    chairs[ii].highlight=false;
                }
                return (-i-1);
            }
            else
            {
                chairs[i].highlight=false;
            }
        }
        for(int i=0; i<cook_tools.size(); ++i)
        {
            if( abs(cook_tools[i].Pos.Y-player.Y)<70 && abs(cook_tools[i].Pos.X-player.X)<70 )
            {
                cook_tools[i].highlight=true;
                int test=i;
                for( int ii=i+1; ii<cook_tools.size(); ++ii )
                {
                    cook_tools[ii].highlight=false;
                }
                return (i+1);
            }
            else
            {
                cook_tools[i].highlight=false;
            }
        }
        return 0;
    }

    void player_pos_change(int& number)
    {
        if( number>=50 )
        {
            player.Y+=get_small(650-player.Y,10);
        }
        if( (number%50)>=10 )
        {
            player.Y-=get_small(player.Y-50,10);
        }
        if( (number%10)>=5 )
        {
            player.X+=get_small(950-player.X,10);
        }
        if( (number%5)>0 )
        {
            player.X-=get_small(player.X-50,10);
        }
    }

    void draw_furniture()
    {
        string box=( to_string(total)+"円" );
        set_color(8,8);
        fillrectangle(890-textwidth(box.c_str()),750,890,750+textheight(box.c_str()));
        set_color(1,1);
        outtextxy( 890-textwidth(box.c_str()),750,box.c_str() );

        set_color(7,7);
        fillrectangle(  clock.X-75,clock.Y-5,clock.X+75,clock.Y+5);
        set_color(4,4);
        fillrectangle( clock.X-75,clock.Y-5,clock.X+75-times/30,clock.Y+5);

        for(auto& i:chairs)
        {
            if( i.highlight )
            {
                set_color(3,3);
                fillrectangle( i.Pos.X-30,i.Pos.Y-30,i.Pos.X+30,i.Pos.Y+30 );
            }
            else
            {
                setcolor(BROWN);
                setfillcolor(BROWN);
                fillrectangle( i.Pos.X-30,i.Pos.Y-30,i.Pos.X+30,i.Pos.Y+30 );
            }
            set_color(7,7);
            string box( to_string( i.number ) );
            outtextxy( i.Pos.X-textwidth(box.c_str())/2,
                       i.Pos.Y-textheight(box.c_str())/2, box.c_str() );
            if( i.food.compare("")!=0 )
            {
                string box( i.food );
                outtextxy( i.Pos.X-textwidth(box.c_str())/2,
                           i.Pos.Y+40-textheight(box.c_str())/2, box.c_str() );
            }
        }

        setcolor(BROWN);
        setfillcolor(BROWN);
        fillrectangle( 500,160,1000,240 );

        int num=1;
        for(auto& i:cook_tools)
        {
            if( i.highlight )
            {
                set_color(0,0);
                fillrectangle( i.Pos.X-30,i.Pos.Y-30,i.Pos.X+30,i.Pos.Y+30 );
            }
            else
            {
                set_color(num,num);
                fillrectangle( i.Pos.X-30,i.Pos.Y-30,i.Pos.X+30,i.Pos.Y+30 );
            }
            if( !i.food.empty() && !(throwing || stoping || cooking || sending) )
            {
                i.progress++;

                if( 0<i.progress && i.progress<=300 )
                {
                    set_color(7,7);
                    fillrectangle( i.Pos.X-30,i.Pos.Y+40,i.Pos.X+30,i.Pos.Y+45 );
                    set_color(4,4);
                    fillrectangle( i.Pos.X-30,i.Pos.Y+40,i.Pos.X-30+i.progress/5,i.Pos.Y+45 );
                }
                else if( i.progress>300 )
                {
                    set_color(4,4);
                    fillrectangle( i.Pos.X-30,i.Pos.Y+40,i.Pos.X+30,i.Pos.Y+45 );
                }
            }
            num++;
        }
    }

    void draw_line(bool set_new_item,int number,string& food_name)
    {
        cleardevice();
        set_color(0,0);

        float Pos[2]= { (float)player.X,(float)player.Y };
        float player_time=pow(( (float) ((player.Y-50)*2) )/50,0.5 );
        float table_time=pow(( (float) ((chairs[chosen].Pos.Y-50)*2) )/50,0.5 );

        float length=(float)(player.X-chairs[chosen].Pos.X);

        float v_x=length/(player_time+table_time);
        float v_y=(float)((player.Y-50)*2)/player_time;

        if( set_new_item )
        {
            flying_items.emplace_back( Pos[0],Pos[1],v_x,v_y,number,(int)(player_time*6),(int)(table_time*6),food_name);
            return;
        }

        int times=(int)(player_time*100);
        for(int i=0; i<times; ++i)
        {
            Pos[0]-=v_x*0.01;
            v_y-=50*0.01;
            Pos[1]-=v_y*0.01;
            if( i%100>20 && i%100<80 )
            {
                circle((int)Pos[0],(int)Pos[1],1);
            }
        }

        times=(int)(table_time*100);
        for(int i=0; i<times; ++i)
        {
            Pos[0]-=v_x*0.01;
            v_y+=50*0.01;
            Pos[1]+=v_y*0.01;
            if( i%100>20 && i%100<80 )
            {
                circle((int)Pos[0],(int)Pos[1],1);
            }
        }

        show_bells();
        show_player_item();
        set_color(4,4);
        fillcircle( player.X,player.Y,25 );
    }

    void draw_line()
    {
        cleardevice();
        set_color(0,0);

        float Pos[2]= { (float)player.X,(float)player.Y };
        float player_time=pow(( (float) ((player.Y-50)*2) )/50,0.5 );
        float table_time=pow(( (float) ((chairs[chosen].Pos.Y-50)*2) )/50,0.5 );

        float length=(float)(player.X-chairs[chosen].Pos.X);

        float v_x=length/(player_time+table_time);
        float v_y=(float)((player.Y-50)*2)/player_time;

        int times=(int)(player_time*100);
        for(int i=0; i<times; ++i)
        {
            Pos[0]-=v_x*0.01;
            v_y-=50*0.01;
            Pos[1]-=v_y*0.01;
            if( i%100>20 && i%100<80 )
            {
                circle((int)Pos[0],(int)Pos[1],1);
            }
        }

        times=(int)(table_time*100);
        for(int i=0; i<times; ++i)
        {
            Pos[0]-=v_x*0.01;
            v_y+=50*0.01;
            Pos[1]+=v_y*0.01;
            if( i%100>20 && i%100<80 )
            {
                circle((int)Pos[0],(int)Pos[1],1);
            }
        }

        show_bells();
        show_player_item();
        set_color(4,4);
        fillcircle( player.X,player.Y,25 );
    }

    void stop_button()
    {
        for(int i=0; i<leave.size(); ++i)
        {
            touhou::place_button2( &leave[i],0,0,0,0,0,i,8,7 );
        }
        FlushBatchDraw();
    }

    void player_stop()
    {
        ExMessage msg;

        stop_button();
        while(1)
        {
            while( peekmessage(&msg,EX_MOUSE) )
            {
                if( msg.message==WM_LBUTTONDOWN )
                {
                    if( abs(leave[1].core_pos.X-msg.x)<leave[1].button_halve_size.X &&
                            abs(leave[1].core_pos.Y-msg.y)<leave[1].button_halve_size.Y )
                    {
                        touhou::place_button( &leave[0],0,0,0,0,0,8,8,-1 );
                        stoping=false;
                        return;
                    }
                    else if( abs(leave[2].core_pos.X-msg.x)<leave[2].button_halve_size.X &&
                             abs(leave[2].core_pos.Y-msg.y)<leave[2].button_halve_size.Y )
                    {
                        stoping=false;
                        moveing=false;
                        leave_game=true;
                        return;
                    }
                }
            }
            if( key_instant_reflect(VK_ESCAPE) )
            {
                touhou::place_button( &leave[0],0,0,0,0,0,8,8,-1 );
                stoping=false;
                return;
            }
            if( key_instant_reflect('A') )
            {
                leave[1].highlight=true;
                leave[2].highlight=false;
                stop_button();
            }
            if( key_instant_reflect('D') )
            {
                leave[1].highlight=false;
                leave[2].highlight=true;
                stop_button();
            }
            if( key_instant_reflect(VK_SPACE) )
            {
                if( leave[1].highlight )
                {
                    touhou::place_button( &leave[0],0,0,0,0,0,8,8,-1 );
                    stoping=false;
                    return;
                }
                else if( leave[2].highlight )
                {
                    stoping=false;
                    moveing=false;
                    return;
                }
            }
            Sleep(16);
        }
    }

    void send_reflut(int num)
    {
        if( num==0 )
        {
            items_buttons[0].highlight=true;
            items_buttons[1].highlight=false;
            send_buttons[1].highlight=false;
            send_buttons[2].highlight=false;
        }
        else
        {
            items_buttons[0].highlight=false;
            items_buttons[1].highlight=false;
            send_buttons[1].highlight=false;
            send_buttons[2].highlight=false;
        }
    }

    void player_throw()
    {
        for(auto& i:chairs)
        {
            if( i.number==chosen )
            {
                set_color(1,1);
                fillrectangle( i.Pos.X-35,i.Pos.Y-35,i.Pos.X+35,i.Pos.Y+35 );
            }
            else
            {
                set_color(8,8);
                fillrectangle( i.Pos.X-35,i.Pos.Y-35,i.Pos.X+35,i.Pos.Y+35 );
            }
        }
        draw_customer();
        draw_furniture();

        FlushBatchDraw();

        if( key_instant_reflect(VK_ESCAPE) )
        {
            stoping=true;
        }
        if( key_instant_reflect('L') )
        {
            throwing=!throwing;

            cleardevice();
            draw_customer();
            show_bells();
            show_player_item();
            set_color(4,4);
            fillcircle( player.X,player.Y,25 );
            draw_furniture();

            FlushBatchDraw();
            return;
        }
        if( key_instant_reflect(VK_SPACE) )
        {
            if( !chairs[chosen].sending && chairs[chosen].waitting && chairs[chosen].food.compare("")==0 && items.size()>0 )//送菜投掷
            {
                chosen_item=-1-chosen;
                send_reflut(0);
                sending=true;
            }
        }
        if( key_instant_reflect('W') )
        {
            chosen--;
            if( chosen<0 )
            {
                chosen+=4;
            }
            draw_line();
        }
        if( key_instant_reflect('S') )
        {
            chosen++;
            if( chosen>3 )
            {
                chosen-=4;
            }
            draw_line();
        }
        if( key_instant_reflect('A') )
        {
            chosen-=2;
            if( chosen<0 )
            {
                chosen+=4;
            }
            draw_line();
        }
        if( key_instant_reflect('D') )
        {
            chosen+=2;
            if( chosen>3 )
            {
                chosen-=4;
            }
            draw_line();
        }
        Sleep(5);
    }

    void show_sending()
    {
        for( int i=0; i<send_buttons.size(); ++i )
        {
            touhou::place_button2(&send_buttons[i],0,0,0,0,0,7,8,1);
        }
        for( int i=0; i<items_buttons.size(); ++i )
        {
            touhou::place_button2(&items_buttons[i],0,0,0,0,0,7,8,1);
        }
    }

    void player_send()
    {
        if( key_instant_reflect(VK_ESCAPE) )
        {
            stoping=true;
        }
        if( key_instant_reflect('L') )
        {
            sending=!sending;

            if( throwing && !send_buttons[1].comment.empty() )
            {
                chairs[chosen].sending=true;
                draw_line(true,chosen,send_buttons[1].comment);
                //items.erase( items.begin() );

                for(int i=0; i<items.size(); ++i)
                {
                    if( (items_buttons.end()-1-i)->comment.empty() )
                    {
                        items.erase(items.end()-1-i);
                    }
                }

                send_buttons[1].comment.clear();
            }
            else if( !send_buttons[1].comment.empty() )
            {

                for(int i=0; i<items.size(); ++i)
                {
                    if( (items_buttons.end()-1-i)->comment.empty() )
                    {
                        items.erase(items.end()-1-i);
                    }
                }

                chairs[-chosen_item-1].food=send_buttons[1].comment;
                send_buttons[1].comment="";
            }

            send_reflut(1);
            cleardevice();
            draw_customer();
            show_bells();
            show_player_item();
            set_color(4,4);
            fillcircle( player.X,player.Y,25 );
            draw_furniture();

            if( throwing )
            {
                draw_line();
            }
            FlushBatchDraw();
            return;
        }
        if( key_instant_reflect('A') )
        {
            if( !send_buttons[1].highlight && !send_buttons[2].highlight )
            {
                items_buttons[0].highlight=true;
                items_buttons[1].highlight=false;
            }
            else
            {
                send_buttons[1].highlight=true;
                send_buttons[2].highlight=false;
            }
        }
        if( key_instant_reflect('D') )
        {
            if( !send_buttons[1].highlight && !send_buttons[2].highlight )
            {
                items_buttons[0].highlight=false;
                items_buttons[1].highlight=true;
            }
            else
            {
                send_buttons[1].highlight=false;
                send_buttons[2].highlight=true;
            }
        }
        if( key_instant_reflect('W') )
        {
            if( items_buttons[0].highlight )
            {
                send_buttons[1].highlight=true;
                items_buttons[0].highlight=false;
            }
            else if( items_buttons[1].highlight )
            {
                send_buttons[2].highlight=true;
                items_buttons[1].highlight=false;
            }
        }
        if( key_instant_reflect('S') )
        {
            if( send_buttons[1].highlight )
            {
                send_buttons[1].highlight=false;
                items_buttons[0].highlight=true;
            }
            else if( send_buttons[2].highlight )
            {
                send_buttons[2].highlight=false;
                items_buttons[1].highlight=true;
            }
        }
        if( key_instant_reflect(VK_SPACE) )
        {
            if( send_buttons[1].highlight )
            {
                if( items_buttons[0].comment.compare("")==0 )
                {
                    items_buttons[0].comment=send_buttons[1].comment;
                    send_buttons[1].comment="";
                }
                else if( items_buttons[1].comment.compare("")==0 )
                {
                    items_buttons[1].comment=send_buttons[1].comment;
                    send_buttons[1].comment="";
                }
            }
            else if( send_buttons[2].highlight )
            {
                if( items_buttons[0].comment.compare("")==0 )
                {
                    items_buttons[0].comment=send_buttons[2].comment;
                    send_buttons[2].comment="";
                }
                else if( items_buttons[1].comment.compare("")==0 )
                {
                    items_buttons[1].comment=send_buttons[2].comment;
                    send_buttons[2].comment="";
                }
            }
            else if( items_buttons[0].highlight )
            {
                if( send_buttons[1].comment.compare("")==0 )
                {
                    send_buttons[1].comment=items_buttons[0].comment;
                    items_buttons[0].comment="";
                }
                /*else if( send_buttons[2].comment.compare("")==0 )
                {
                    send_buttons[2].comment=items_buttons[0].comment;
                    items_buttons[0].comment="";
                }*/
            }
            else if( items_buttons[1].highlight )
            {
                if( send_buttons[1].comment.compare("")==0 )
                {
                    send_buttons[1].comment=items_buttons[1].comment;
                    items_buttons[1].comment="";
                }
                /*else if( send_buttons[2].comment.compare("")==0 )
                {
                    send_buttons[2].comment=items_buttons[1].comment;
                    items_buttons[1].comment="";
                }*/
            }
        }
        show_sending();
        FlushBatchDraw();
        Sleep(16);
    }

    void player_normal()
    {
        int test=0;
        if( key_instant_reflect(VK_ESCAPE) )
        {
            stoping=true;
        }
        if( key_instant_reflect('L') && items.size()>0 )
        {
            throwing=!throwing;
            draw_line();
        }
        if( key_instant_reflect(VK_SPACE) )
        {
            if( chosen_item>0 && cook_tools[chosen_item-1].food.empty() && items.size()<2 )//做饭
            {
                cook_system.food="";
                cook_system.chosen_item=-1;
                cook_system.stop=false;
                cooking=true;
            }
            else if( chosen_item>0 && !cook_tools[chosen_item-1].food.empty() && cook_tools[chosen_item-1].progress>300 )//
            {
                cook_tools[chosen_item-1].progress=0;
                items.emplace_back( cook_tools[chosen_item-1].food );
                cook_tools[chosen_item-1].food="";

                set_color(8,8);
                fillrectangle( cook_tools[chosen_item-1].Pos.X-30,cook_tools[chosen_item-1].Pos.Y+40,
                               cook_tools[chosen_item-1].Pos.X+30,cook_tools[chosen_item-1].Pos.Y+45 );
                /////////////////////////!!!!核心!!!!!///////
            }
            else if( chosen_item<0 && chairs[-1-chosen_item].waitting && chairs[-1-chosen_item].food.empty() && items.size()>0 )//送菜
            {
                send_reflut(0);
                sending=true;
                show_sending();
            }
        }
        if( GetAsyncKeyState('W')&0x8000 )
        {
            set_color(8,8);
            fillcircle( player.X,player.Y,25 );
            player.Y-=get_small(player.Y-50,10);
            test+=50;
        }
        if( GetAsyncKeyState('S')&0x8000 )
        {
            set_color(8,8);
            fillcircle( player.X,player.Y,25 );
            player.Y+=get_small(610-player.Y,10);
            test+=10;
        }
        if( GetAsyncKeyState('A')&0x8000 )
        {
            set_color(8,8);
            fillcircle( player.X,player.Y,25 );
            player.X-=get_small(player.X-50,10);
            test+=5;
        }
        if( GetAsyncKeyState('D')&0x8000 )
        {
            set_color(8,8);
            fillcircle( player.X,player.Y,25 );
            player.X+=get_small(950-player.X,10);
            test+=1;
        }
        if( GetAsyncKeyState('Z')&0x8000 )//驱赶客人
        {
            for( const auto& i:chairs )
            {
                if( i.highlight )
                {
                    for( auto& ii:customers )
                    {
                        if( ii.target.X==i.Pos.X && ii.target.Y==i.Pos.Y && ii.sitting )
                        {
                            ii.progress=-666;
                            ii.sitting=false;
                            points.push_back(ii.point);
                            for( auto& iii:bells )
                            {
                                if( ii.point==iii.num )
                                {
                                    iii.target.Y=1000;
                                }
                            }
                            ii.target= {1300,600};
                        }
                    }
                    break;
                }
            }
        }

        for( const auto& i:chairs )
        {
            if( abs(i.Pos.X-player.X)<50 && abs(i.Pos.Y-player.Y)<50 )
            {
                player_pos_change(test);
                return;
            }
        }
        if( abs(player.X-table_center.X)<280 && abs(player.Y-table_center.Y)<60  )
        {
            player_pos_change(test);
        }
    }

    void player_move()
    {
        if( stoping )//暂停时间
        {
            player_stop();
        }
        else if( cooking )
        {
            cook_system.cooking_continue(chosen_item-1);
            if( cook_system.stoping )
            {
                stoping=true;
                cook_system.stoping=false;
            }
            else if(cook_system.stop)
            {
                cook_system.stop=false;
                cooking=false;
                cook_tools[ chosen_item-1 ].food = cook_system.food;

                cleardevice();
            }
        }
        else if( sending )
        {
            player_send();
        }
        else if( throwing )//投掷时间
        {
            player_throw();
        }
        else//普通时间
        {
            player_normal();
        }
    }

    void show_player_item()
    {
        set_color(7,8);
        fillrectangle( 600,700,800,800 );
        for(int i=0; i<items_buttons.size(); ++i)
        {
            if( i<items.size() )
            {
                items_buttons[i].comment=items[i].name;
            }
            else
            {
                items_buttons[i].comment="";
            }
            touhou::place_button2( &items_buttons[i],0,0,0,0,0,7,8,1 );

        }
    }

    void customer_add(int* num,int *test)
    {
        *num+=10;
        set_color(6,6);
        if( *num>(int)(1440*record)+customers.size()*50 )
        {
            customer box;
            customers.insert(customers.begin(),box);
            *num=0;
            *test=rand()%(int)(1440*record);
        }
    }

    void show_end_menu()
    {
        while( end_menu.button_halve_size.X<300 )
        {
            end_menu.button_halve_size.X+=25;
            end_menu.button_halve_size.Y+=10;

            touhou::place_button2( &end_menu,0,0,0,0,0,1,1,-1 );
            FlushBatchDraw();
            Sleep(10);
        }
        int show_total=-1;
        while( show_total<total )
        {
            if( show_total+10000<total )
            {
                show_total+=413;
            }
            else if( show_total+1000<total )
            {
                show_total+=213;
            }
            else if( show_total+500<total )
            {
                show_total+=63;
            }
            else if( show_total+20<total )
            {
                show_total+=7;
            }
            else
            {
                show_total++;
            }
            string box=( to_string(show_total)+"円" );
            set_color(1,1);
            fillrectangle(500,400,550,400+textheight(box.c_str()));
            outtextxy( 550-textwidth(box.c_str()),400,box.c_str() );
            FlushBatchDraw();
            Sleep(1);

        }
        touhou::place_button2( &end_button,0,0,0,0,0,6,6,7 );
        FlushBatchDraw();
    }

    void time_leaveing()
    {
        times++;
        if( times>4500 )
        {
            stoping=false;
            moveing=false;

            show_end_menu();
            Sleep(300);
            ExMessage msg;
            while( 1 )
            {
                Sleep(16);
                while( peekmessage(&msg,EX_MOUSE) )
                {
                    if( msg.message==WM_LBUTTONDOWN )
                    {
                        if( msg.x-end_button.core_pos.X<=end_button.button_halve_size.X &&
                                msg.y-end_button.core_pos.Y<=end_button.button_halve_size.Y )
                        {
                            stoping=false;
                            moveing=false;
                            leave_game=false;
                            return;
                        }
                    }
                }
            }
        }
    }

    void game_going()
    {

        times=0;
        srand((unsigned)time(NULL));
        int rol=0,test=rand()%7200;
        set_color(4,4);
        cleardevice();
        fillcircle( player.X,player.Y,25 );
        FlushBatchDraw();
        ExMessage msg;
        while(moveing)
        {

            Sleep(15);
            customer_add(&rol,&test);
            customer_move();
            flying_items_move();
            draw_customer();
            move_bells();
            show_bells();

            chosen_item=player_chosen();
            do
            {
                player_move();
            }
            while( throwing || stoping || cooking || sending );
            show_player_item();
            set_color(4,4);
            fillcircle( player.X,player.Y,25 );

            time_leaveing();
            draw_furniture();

            FlushBatchDraw();
        }
    }
};

class player_travel
;

int main ()
{
    touhou game;
    initgraph(1000,800);
    setbkcolor(WHITE);
    BeginBatchDraw();
    while( 1 )
    {
        cleardevice();
        FlushBatchDraw();
        game.strat();
        if(game.game)
        {
            business doing;
            doing.add_key();
            doing.game_going();
            if( doing.leave_game )
            {
                closegraph();
                return 0;
            }
        }
        else if( game.leave_game  )
        {
            closegraph();
            return 0;
        }
    }
}
