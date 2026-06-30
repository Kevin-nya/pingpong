#include "raylib.h" 
class Ball{
    public:
    int x,y;
    int r;
    int speedx, speedy;
    int userscore = 0;
    int compscore = 0;
    void Draw(){
DrawCircle(x,y,r,RED);
    }

    void update(){
        x= x+speedx;
        y = y+speedy;
        if(y+r>=GetScreenHeight()|| y-r<=0){
            speedy *= -1;
        }
    
        if(x<=0){
       resetball();
       userscore++;
    }
    
    
    if(x>=GetScreenWidth()){
         resetball();
         compscore++;   
    }
  }
  void resetball()
  {
        x=GetScreenWidth()/2;
        y=GetScreenHeight()/2;

        int change[2] ={-1,1};
        speedx *= change[GetRandomValue(0,1)];
        speedy *= change[GetRandomValue(0,1)];
        
    }

};

class urec{
    public:
    float x;
    float y;
    float w;
    float h;
    float speed;
    
    void Draw(){
        DrawRectangle(x,y,w,h,BLUE);
    }
   void update(){
      /* if(IsKeyDown(KEY_D)){
            y =y + speed;

        }
        if(IsKeyDown(KEY_U)){
            y = y-speed;
        }
        */
       Vector2 mousePos = GetMousePosition();
y = mousePos.y;
/*x = mousePos.x;*/
        limit();
    }
    //This function is to limit the user rectangle within the screen
    void limit(){

    
        if(y+h>=GetScreenHeight()){
            y = GetScreenHeight()-h;
        }

        if(y<=0){
            y=0;
        }
    }
    
};

class crec: public urec{
    public:
    void update(int b_y){
        if(y + h/2 > b_y){
            y = y - speed;
        }

        if(y + h/2 < b_y){
            y = y + speed;
        }
    }
};

int main () {
    int SW = 1200;
    int SH = 600;
    
    Ball b;
    b.x =SW/2;
    b.y=SH/2;
    b.r =50;
    b.speedx =5;
    b.speedy=5;
     
    urec u;
    u.x =SW-100;
    u.y =SH/2;
    u.w = 20;
    u.h = 100;
    u.speed = 5;
    
    crec c;
    c.x = 100;
    c.y = SH/2;
    c.w = 20;
    c.h = 100;
    c.speed = 5;    


    
    InitWindow(SW,SH, "PingPong");

    InitAudioDevice();
    Sound impactSound = LoadSound("/home/kevin/Downloads/pingpong/sound/ballimpact.mp3");
    SetTargetFPS(60);
    while (WindowShouldClose() == false)
    {
        BeginDrawing();
        ClearBackground(GRAY);
        b.Draw();
        b.update();
        u.Draw();
        u.update();
        c.Draw();
        c.update(b.y);
        
       DrawLine(SW/2,0,SW/2,SH,WHITE);

        if(CheckCollisionCircleRec({(float)b.x,(float)b.y},b.r,{u.x,u.y,u.w,u.h})){
            b.speedx *= -1;
            PlaySound(impactSound);
        }
        if(CheckCollisionCircleRec({(float)b.x,(float)b.y},b.r,{c.x,c.y,c.w,c.h})){
            b.speedx *= -1;
            PlaySound(impactSound);
         
        }
        if (b.compscore == 5){
            DrawText("Cmputer Wins",SW/2,SH/2,300,WHITE);
            
        }
       //DrawText("Comp", 100, 50, 20, WHITE);
       //DrawText("User", SW-200, 50, 20, WHITE);
       DrawText(TextFormat("%i",b.userscore), SW-200, 100, 20, WHITE);
       DrawText(TextFormat("%i", b.compscore), 100, 100, 20, WHITE);

       EndDrawing();
    }
       CloseWindow();
 }