

#include "stdio.h"
#include "math.h"
#include "raylib.h"
#include "time.h"
#include "stdbool.h"

#define CELL_AMOUNT 20
#define RADIUS 10
//700x300 je stred zmensim pre test
#define WIDTH 200
#define HEIGHT 300 
#define SPEED 50
#define FPS 60

bool game = true;



typedef struct {
   float x, y, vx, r, vy, fx ,fy, timer, color_status, race, reproduction;
   bool alive,aggravation;   
} Cell;

Cell cells[100];




void Adding_Cells()
{
    float r = RADIUS;
    
    
    
    
    for(int i = 0; i <CELL_AMOUNT; i++)
    {    
    
        cells[i].r = r;  
        cells[i].x = GetRandomValue(r, WIDTH-r);
        cells[i].y = GetRandomValue(r, HEIGHT-r);
        
        cells[i].vx = GetRandomValue(-SPEED, SPEED);
        cells[i].vy = GetRandomValue(-SPEED, SPEED);
        
        cells[i].fx = 0;
        cells[i].fy = 0;
        
        cells[i].race = GetRandomValue(0,3);
        
        cells[i].timer = 0.0f;
        
        //set the cell to be alive
        cells[i].alive = true;
        
        cells[i].aggravation = false;
        
        cells[i].color_status = 0;
                
         
              
    }
}



void birth()
{
    
   float r = RADIUS;
   int i = CELL_AMOUNT+1;
       
    
    cells[i].r = r;  
    cells[i].x = GetRandomValue(r, WIDTH-r);
    cells[i].y = GetRandomValue(r, HEIGHT-r);
        
     cells[i].vx = GetRandomValue(-SPEED, SPEED);
     cells[i].vy = GetRandomValue(-SPEED, SPEED);
        
     cells[i].fx = 0;
     cells[i].fy = 0;
        
     cells[i].race = GetRandomValue(0,3);
        
     cells[i].timer = 0.0f;
        
        //set the cell to be alive
     cells[i].alive = true;
        
     cells[i].aggravation = false;
        
     cells[i].color_status = 0;
      
         
               
}

void collide()
{
    for(int i = 0; i<CELL_AMOUNT; i++)
    {
        for(int j = i+1; j<CELL_AMOUNT; j++)
        {
            bool isCollide = CheckCollisionCircles((Vector2){cells[i].x, cells[i].y}, cells[i].r,(Vector2){cells[j].x, cells[j].y}, cells[j].r);
            
            
            //if the cels collide and ghey are both alive 
            if(isCollide == true&&cells[i].alive==true&&cells[j].alive == true)
            {
                //ifthey bump and they are a different race they get aggravated
                if(cells[i].race != cells[j].race)
                {
                //when attacking i will set theyre color to red etc andf also get the combat result basically which desides who wins
                    cells[i].aggravation = true;
                    cells[i].color_status = 1;
                    cells[j].color_status = 1;
                    cells[i].timer += GetFrameTime();
                    cells[j].timer += GetFrameTime();
                    
                    int combat = GetRandomValue(0,100);
            
                    if(combat <=50 && cells[i].aggravation == true)
                    {
                        cells[i].alive = false;
                        cells[j].color_status = 0;
                
                    }
                    else if(combat > 50 && cells[j].aggravation == true)
                    {
                        cells[j].alive = false;
                        cells[i].color_status = 0;
                
                    }
                   
                    
                 }
                 //else if they are the same 
                 else if(cells[i].race == cells[j].race)
                 {    
                    int reproduction_chance = 25;
                    
                    if(reproduction_chance == 25)
                    {
                        birth();
                        
                    }

                  } 
                   
 
            }
            

                        
                   
        }   
    }
}

void draw_circles()
{    
    Color color;
    
    for(int i = 0;i<CELL_AMOUNT;i++)

    {  
        if(cells[i].race == 0)
        {
            color = BLUE;
            
        }
        else if(cells[i].race ==1)
        {
            color = RED;
        }
        else if(cells[i].race == 2)
        {
            color = PURPLE;
        }
        else if(cells[i].race == 3)
        {
            color = YELLOW;
        }
   
        if(cells[i].alive == false) continue;
       DrawCircle(cells[i].x,cells[i].y, cells[i].r, color);
    }
}




//here i will have to cmpute where each one goes , so direction and how fast/how far
void compute()
{
    for (int i =0; i<CELL_AMOUNT; i++)
    {      
        int move_decision = GetRandomValue(0,100);
    //direction choice is which direction the cell goes
        int direction_choice = GetRandomValue(1,4);
       //how far the cell goers in that direction
        int travel_distance = 15; 
          //add time 
        cells[i].timer  += GetFrameTime();
        
        
        
        //small summary so there is A 50 PERCENT CHANCE THEY MOVE
        
        
        //JUH
        if(direction_choice == 1 && cells[i].timer >= 0.2f && move_decision >= 50)
        {//go to the y directin sicne 1 is JUH travel distance amount. x isnt changed so no need for that
            cells[i].y -= travel_distance;
            cells[i].timer = 0.0f;
        }
        
        //Východ i only add to x sincwe its going right
        else if(direction_choice == 2 && cells[i].timer >= 0.2f && move_decision >= 50)
        {
            cells[i].x += travel_distance;
            cells[i].timer = 0.0f;
        }

        //SEVER 
        else if(direction_choice == 3 && cells[i].timer >= 0.2f && move_decision >= 50)
        {
            cells[i].y += travel_distance;
            cells[i].timer = 0.0f;
        }

        //zapad
        else if(direction_choice == 4 && cells[i].timer >= 0.2f && move_decision >= 50)
        {
            //just take away from x since its gouing left
            cells[i].x -= travel_distance;
            cells[i].timer = 0.0f;
        }
                        
    }
}

void click_on_cell()
{    
   
    Vector2 mousePos = GetMousePosition();
    
    
    
    for(int i =0; i<CELL_AMOUNT; i++)
    {    
        Vector2 ballPosition = { cells[i].x, cells[i].y};
        float ballRadius = RADIUS;
//i can change the q to for exaple a mouse click but for now it will do
        if (CheckCollisionPointCircle(mousePos, ballPosition, ballRadius) && IsKeyPressed(KEY_Q)) 
        {
            printf("ouch nig-\n");
            cells[i].alive = false;
                
        }
    }

}
//this function will decide basically what window is open/closed
void window_chooser()
{
    if(IsKeyPressed(KEY_W))
    {
        if(game == true)
        {
            game = false;
        }
        else
        {
            game = true;
        }
    }

}


//the name stands for itself ngl
void cell_stats()
{
    ClearBackground(WHITE);
    
    
    for(int i = 0; i<CELL_AMOUNT; i++)
    {
        int name = cells[i].race;
        
        
        
        //blue
             if(name==0)
             {
                
             }
             if(name==1)
             {
                
             }     
    }
    
    
    
}








int main()
{
    InitWindow(800, 450, "raylib example - basic window");
    SetTargetFPS(FPS);
    Adding_Cells();    
    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(BLACK);
            
            if(game == true)
            {
                draw_circles();
                collide(); 
                compute();
                click_on_cell();
                window_chooser();                
             }
             
             else if(game == false)
             {
                cell_stats();
                window_chooser();
             }
                
        EndDrawing();
    }

    CloseWindow();

    return 0;
}