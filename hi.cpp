#include "raylib.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

/*TO DO LIST



*/

struct Attack{
    std::string name;
    int damage;
    float cooldown;
    float countdown;
    Sound atkSound;
 };


struct Velocity {
    float dx;
    float dy;
};

struct Position {
    float x;
    float y;

};

struct Stats {
    std::string name;
    int health;
    float speed;

    float width;
    float height;

    std::string direction;

    std::string style;
    

};



struct Animation {
    Texture2D texture;
    int frameCount;
    int currentFrame;
    float frameTime;
    float timer;
    Vector2 pos;
};







class Player{
    public:
        Attack m1;
        Attack m2;
        Attack m3;

        Stats stats;
        Position pos;
        Velocity velo;
        Rectangle currentPlayerRec;
        Rectangle playerFeet;

        Position oldPos;
        Position startingPos;

        bool isGrounded = false;
        float timeInAir;

        Color colour;
        float jumpTimer = 0.8f;
        bool isJumped = false;
        bool isCollided = false;

        virtual void move() {
            if(IsKeyDown(KEY_W) && isGrounded){
                isJumped = true;
                isGrounded = false;
            }  

            if(isJumped && jumpTimer > 0 && !isGrounded) {
                float delta = GetFrameTime();
                pos.y -= 15;
                jumpTimer -= delta;
                //std::cout << jumpTimer << "\n";
            }
            else{
                jumpTimer = 0.8f;
                isJumped = false;
            }
                
              
            if(IsKeyDown(KEY_A)){
                pos.x -= velo.dx;
                stats.direction = "left";
            } 
            if(IsKeyDown(KEY_D)){
                stats.direction = "right";
                pos.x += velo.dx;
            } 
                    
        }

        void boundaries(int screenWidth, int screenHeight) {
            if(pos.x <= 0) pos.x = 0;
            if(pos.x + stats.width >= screenWidth) pos.x = screenWidth - stats.width;
            if(pos.y <= 0) pos.y = 0;
            if(pos.y + stats.height >= screenHeight - 100){
                isGrounded = true;
                pos.y = screenHeight - 100 - stats.height;
            } 
            
        }

        virtual bool atk1(Rectangle otherPlayerRec) = 0;
        virtual bool atk2(Rectangle otherPlayerRec) = 0;
        virtual bool atk3(Rectangle otherPlayerRec) = 0;

        void draw() {
            DrawRectangle(pos.x,pos.y,stats.width,stats.height,colour);
        }
        void takeDamage(int damage) {
            stats.health -= damage;
        }
        
        bool isDead() {
            if(stats.health > 0) {
                return false;
            }
            return true;
        }

        void drawHp(int posX, int posY) {
            std::string hp = stats.style + " HP: " + std::to_string(stats.health);
            DrawText(hp.c_str(), posX,posY,35,BLACK);
        }

        void gravity() {
            if(!isGrounded) {
                float delta = GetFrameTime();
                timeInAir += delta * 35;
                pos.y += timeInAir;
                //std::cout << timeInAir << "\n";
            }
            else{
                timeInAir = 0.0f;
            }
        }

        
};

class Zoro : public Player{
    public:
        float rushTime = 2.0;
        Zoro(Position p, Position startingP) {
            m1 = {"Slash",10,0.3f,0.3f,LoadSound("sounds/swordSlash1.mp3")};
            m2 = {"Quick Dash Slice",40,1.0f,1.0f, LoadSound("sounds/dashSlice.mp3")};
            m3 = {"108 Caliber Pheonix",55,3.0f,3.0f,LoadSound("sounds/108SFX.mp3")};

            stats = {"Pirate Hunter Zoro",300,8.0f,50,70,"right","Zoro"};
            pos = p;

            velo = {stats.speed,stats.speed};

            colour = GREEN;
            currentPlayerRec = {pos.x, pos.y, stats.width, stats.height};

            startingPos = startingP;
        }

        bool atk1(Rectangle otherPlayerRec) override {
            float delta = GetFrameTime();
            m1.countdown -= delta;
            if(m1.countdown > 0) {
                std::string m1CdStr = std::to_string(m1.countdown) + " - Q";
                DrawText(m1CdStr.c_str(),50,60,20,YELLOW);
            }
            else m1.countdown = 0.0f;
            
            if(IsKeyPressed(KEY_E) && m1.countdown == 0) {
                PlaySound(m1.atkSound);
                Rectangle hitbox = {pos.x + 50, pos.y - 18 , 45, stats.height + 36};

                if(stats.direction == "left"){
                    hitbox.x = pos.x - 80;
                    DrawRectangle(hitbox.x,hitbox.y,hitbox.width,hitbox.height,WHITE);
                    m1.countdown = m1.cooldown;

                    if(CheckCollisionRecs(otherPlayerRec,hitbox)) {
                        return true;
                    }
                }
                else{
                    hitbox.x = pos.x + 60;
                    DrawRectangle(hitbox.x,hitbox.y,hitbox.width,hitbox.height,WHITE);
                    m1.countdown = m1.cooldown;

                    if(CheckCollisionRecs(otherPlayerRec,hitbox)) {
                        return true;
                    }
                }
            }
            return false;
        }

        bool atk2(Rectangle otherPlayerRec) override {
            float delta = GetFrameTime();
            m2.countdown -= delta;
            if(m2.countdown > 0) {
                std::string m2CdStr = std::to_string(m2.countdown) + " - E";
                DrawText(m2CdStr.c_str(),50,80,20,YELLOW);
            }
            else m2.countdown = 0.0f;
            
            if(IsKeyPressed(KEY_Q) && m2.countdown == 0) {
                PlaySound(m2.atkSound);
                Rectangle hitbox = {pos.x, pos.y, stats.width, stats.height};

                if(stats.direction == "left"){
                    DrawRectangle(hitbox.x,hitbox.y,hitbox.width,hitbox.height,WHITE);
                    m2.countdown = m2.cooldown;
                    pos.x -= 65;
                    hitbox.x -= 65;
                    

                    if(CheckCollisionRecs(otherPlayerRec,hitbox)) {
                        return true;
                    }
                }
                else{
                    //hitbox.x = pos.x + 50 + 25;
                    DrawRectangle(hitbox.x,hitbox.y,hitbox.width,hitbox.height,WHITE);
                    m2.countdown = m2.cooldown;
                    pos.x += 65;
                    hitbox.x += 65;

                    if(CheckCollisionRecs(otherPlayerRec,hitbox)) {
                        return true;
                    }
                }
            }
            return false;
        }
        float slashDuration = 2.5;
        bool isActive = false;
        std::string theDirection;
        Rectangle hitboxZ;

        bool atk3(Rectangle otherPlayerRec) override {
            float delta = GetFrameTime();
            m3.countdown -= delta;
            if(m3.countdown > 0) {
                std::string m3CdStr = std::to_string(m3.countdown) + " - R";
                DrawText(m3CdStr.c_str(),50,100,20,YELLOW);
            }
            else m3.countdown = 0.0f;
            
            if(isActive && m3.countdown == 0 && slashDuration > 0) {
                 

                if(theDirection == "left") {
                    hitboxZ.x -= 20;
                    DrawRectangle(hitboxZ.x,hitboxZ.y,hitboxZ.width,hitboxZ.height,WHITE);
                }
                else if(theDirection == "right") {
                    hitboxZ.x += 20;
                    DrawRectangle(hitboxZ.x,hitboxZ.y,hitboxZ.width,hitboxZ.height,WHITE);
                    std::cout << "DURATIONZ3: " << slashDuration << "\n";
                }

                if(CheckCollisionRecs(otherPlayerRec, hitboxZ)) {
                    slashDuration = 0.0;
                    return true;
                }
                
                slashDuration -= delta;
                //std::cout << "DURATIONZ3: " << slashDuration << "\n";
            }

            if(slashDuration <= 0) {
                m3.countdown = m3.cooldown;
                isActive = false;
                slashDuration = 2.5;
            }

            if(IsKeyPressed(KEY_R) && m3.countdown == 0 && slashDuration == 2.5) {
                isActive = true;
                PlaySound(m3.atkSound);
                hitboxZ = {pos.x, pos.y, 20, stats.height};
                if(stats.direction == "left"){
                    theDirection = "left";
                }
                else{
                    theDirection = "right";
                    
                }
            }
            return false;
        }


};  

class Sanji : public Player{
    public:
        
        Sanji(Position p, Position startingP) {
            m1 = {"Kick",10,0.3f,0.3f,LoadSound("sounds/kick.mp3")};
            m2 = {"Collier",40,1.0f,3.5f,LoadSound("sounds/collierKick.mp3")};
            m3 = {"Barrage Kicks",1,3.5f,5.0f,LoadSound("sounds/barrageKicks.mp3")};

            stats = {"Black Leg Sanji",300,8.0f,50,70,"left","Sanji"};
            pos = p;

            velo = {stats.speed,stats.speed};

            colour = YELLOW;
            currentPlayerRec = {pos.x, pos.y, stats.width, stats.height};

            startingPos = startingP;
        }

        bool atk1(Rectangle otherPlayerRec) override {
            float delta = GetFrameTime();
            m1.countdown -= delta;
            if(m1.countdown > 0) {
                std::string m1CdStr = std::to_string(m1.countdown) + " - P";
                DrawText(m1CdStr.c_str(),1000,80,20,YELLOW);
            }
            else m1.countdown = 0.0f;

            int randomHitY = rand() % ((int)pos.y + 90 - (int)pos.y - 30) + (int)pos.y;

            if(IsKeyPressed(KEY_P) && m1.countdown == 0) {
                PlaySound(m1.atkSound);
                Rectangle hitbox = {pos.x + 80, randomHitY, 80, 25};

                if(stats.direction == "left"){
                    hitbox.x = pos.x - hitbox.width - 10;
                    DrawRectangle(hitbox.x,hitbox.y,hitbox.width,hitbox.height,BLACK);
                    m1.countdown = m1.cooldown;

                    if(CheckCollisionRecs(otherPlayerRec,hitbox)) {
                        return true;
                    }
                }
                else{
                    hitbox.x = pos.x + 60;
                    DrawRectangle(hitbox.x,hitbox.y,hitbox.width,hitbox.height,BLACK);
                    m1.countdown = m1.cooldown;

                    if(CheckCollisionRecs(otherPlayerRec,hitbox)) {
                        return true;
                    }
                }
            }
            return false;
        }

        bool atk2(Rectangle otherPlayerRec) override {
            float delta = GetFrameTime();
            m2.countdown -= delta;
            if(m2.countdown > 0) {
                //std::cout << "CooldownS: " << m2.countdown << "\n";
                std::string m2CdStr = std::to_string(m2.countdown) + " - L.BRACKET";
                DrawText(m2CdStr.c_str(),1000,60,20,YELLOW);
            }
            else m2.countdown = 0.0f;
            
            if(IsKeyPressed(KEY_LEFT_BRACKET) && m2.countdown == 0) {
                PlaySound(m2.atkSound);

                Rectangle hitbox = {pos.x + 60, pos.y + 5, 100, 35};

                if(stats.direction == "left"){
                    hitbox.x = pos.x - hitbox.width - 25;
                    DrawRectangle(hitbox.x,hitbox.y,hitbox.width,hitbox.height,ORANGE);
                    m2.countdown = m2.cooldown;

                    if(CheckCollisionRecs(otherPlayerRec,hitbox)) {
                        return true;
                    }
                }
                else{
                    hitbox.x = pos.x + 75;
                    DrawRectangle(hitbox.x,hitbox.y,hitbox.width,hitbox.height,ORANGE);
                    m2.countdown = m2.cooldown;

                    if(CheckCollisionRecs(otherPlayerRec,hitbox)) {
                        return true;
                    }
                }
            }
            return false;
        }
        
        float barrageDuration = 2.0;
        bool isActive = false;

        bool atk3(Rectangle otherPlayerRec) override {
           float delta = GetFrameTime();
            m3.countdown -= delta;
            if(m3.countdown > 0) {
                std::string m3CdStr = std::to_string(m3.countdown) + " - R.BACKET";
                DrawText(m3CdStr.c_str(),1000,100,20,YELLOW);
            }
            else m3.countdown = 0.0f;

            if(isActive && barrageDuration > 0) {
                barrageDuration -= delta;
            }
            if(barrageDuration <= 0) {
                m3.countdown = m3.cooldown;
                barrageDuration = 2.0;
                isActive = false;
            }



            int randomHitY = rand() % ((int)pos.y + 60 - (int)pos.y) + (int)pos.y;

            if(IsKeyDown(KEY_RIGHT_BRACKET) && m3.countdown == 0 && barrageDuration > 0) {
                

                if(!IsSoundPlaying(m3.atkSound)) {
                    PlaySound(m3.atkSound);
                }

                Rectangle hitbox = {pos.x + 60, randomHitY, 125, 20};

                if(stats.direction == "left"){
                    hitbox.x = pos.x - hitbox.width - 25;
                    DrawRectangle(hitbox.x,hitbox.y,hitbox.width,hitbox.height,BLACK);
                    isActive = true;

                    if(CheckCollisionRecs(otherPlayerRec,hitbox)) {
                        return true;
                    }
                }
                else{
                    hitbox.x = pos.x + stats.width + 25;
                    DrawRectangle(hitbox.x,hitbox.y,hitbox.width,hitbox.height,BLACK);
                    isActive = true;

                    if(CheckCollisionRecs(otherPlayerRec,hitbox)) {
                        return true;
                    }
                }
            }
            return false;
        }



        void move() override{
            if(IsKeyDown(KEY_I) && isGrounded){
                isJumped = true;
                isGrounded = false;
            }  

            if(isJumped && jumpTimer > 0 && !isGrounded) {
                float delta = GetFrameTime();
                pos.y -= 15;
                jumpTimer -= delta;
                //std::cout << jumpTimer << "\n";
            }
            else{
                jumpTimer = 0.8f;
                isJumped = false;
            }
                
              
            if(IsKeyDown(KEY_J)){
                pos.x -= velo.dx;
                stats.direction = "left";
            } 
            if(IsKeyDown(KEY_L)){
                stats.direction = "right";
                pos.x += velo.dx;
            } 
                    
        } 
            
        
};



class Object{
    public:
        struct Details{
            std::string tag;
            Position pos;
            float width;
            float height;
            Color colour;
        };

        Details details;
        Rectangle objectRectHitbox;

        Object() {

        }

        Object(std::string t, Position p, float w, float h, Color c) {
            details = {t,p,w,h,c};
            if(details.tag == "platform") {
                objectRectHitbox = {details.pos.x,details.pos.y,details.width,2};
            }
            else if(details.tag == "wall") {
                objectRectHitbox = {details.pos.x,details.pos.y,details.width,details.height};
            }
            
        }

        void draw() {
            DrawRectangle(details.pos.x, details.pos.y, details.width, details.height, details.colour);
        }

        Rectangle returnRectangle() {
            return objectRectHitbox;
        }

};

int main() {
    srand(time(NULL));
    InitAudioDevice();
    InitWindow(1280,720,"Peice Grounds");
    SetTargetFPS(60);
    const float screenWidth = GetScreenWidth();
    const float screenHeight = GetScreenHeight();



    Zoro* player1 = new Zoro({100,screenHeight/2},{100,screenHeight/2});
    Sanji* player2 = new Sanji({1180,screenHeight/2},{1180,screenHeight/2});

    Player* players[2];
    players[0] = player1;
    players[1] = player2;

    Object floor = Object("platform",{0, screenHeight - 100},screenWidth,100,BLACK);
    Object platform1 = Object("platform",{60, 550},700,35,BLACK);
    

    Object objects[1];

    objects[0] = floor;
    //objects[1] = platform1;
    
    
    Texture2D keybindsImg = LoadTexture("images/keybindsMenu.png");
    



    while(!WindowShouldClose()) {
        
        

        for(int i = 0; i < 2; i++) {
            

            
            players[i]->boundaries(screenWidth,screenHeight);
            
            players[i]->oldPos =  players[i]->pos;

            players[i]->gravity();
            players[i]->move();

            players[i]->currentPlayerRec.x = players[i]->pos.x;
            players[i]->currentPlayerRec.y = players[i]->pos.y;

            players[i]->playerFeet = {players[i]->pos.x, players[i]->pos.y + players[i]->stats.height ,players[i]->stats.width,5};
            DrawRectangle(players[i]->playerFeet.x, players[i]->playerFeet.y, players[i]->playerFeet.width, players[i]->playerFeet.height, RED);

        
                
            if(CheckCollisionRecs(floor.objectRectHitbox, players[i]->playerFeet)) {
                players[i]->isGrounded = true;
                players[i]->isCollided = true;
                
            
            }

            if(players[i]->isCollided) {
                players[i]->isCollided = false;
            }

            else players[i]->isGrounded = false;
            
            
            
        } 
            
            
    

        

        

        BeginDrawing();

        

        
        
        ClearBackground(BLUE);

        DrawText("Hold G for Keybinds",500, 15, 30, BLACK);
        
        floor.draw();

        player1->draw();
        player2->draw();
        
        player1->drawHp(50,20);
        player2->drawHp(1000,20);

        for(int i = 0; i < 2; i++) {
            if(i == 1) {
                if(players[i]->atk1(players[0]->currentPlayerRec)){
                    players[0]->takeDamage(players[i]->m1.damage);
                }
                else if(players[i]->atk2(players[0]->currentPlayerRec)){
                    players[0]->takeDamage(players[i]->m2.damage);
                }
                else if(players[i]->atk3(players[0]->currentPlayerRec)){
                    players[0]->takeDamage(players[i]->m3.damage);
                }
                if(players[i]->isDead()) {
                    players[0]->pos = players[0]->startingPos;
                    players[i]->pos = players[i]->startingPos;
                    players[i]->stats.health = 300;
                    players[0]->stats.health = 300;
                }
            }

            else{
                if(players[i]->atk1(players[1]->currentPlayerRec)){
                    players[1]->takeDamage(players[i]->m1.damage);
                }
                else if(players[i]->atk2(players[1]->currentPlayerRec)){
                    players[1]->takeDamage(players[i]->m2.damage);
                }
                else if(players[i]->atk3(players[1]->currentPlayerRec)){
                    players[1]->takeDamage(players[i]->m3.damage);
                }
                if(players[i]->isDead()) {
                    players[1]->pos = players[1]->startingPos;
                    players[i]->pos = players[i]->startingPos;
                    players[i]->stats.health = 300;
                    players[1]->stats.health = 300;
                }
                
            }
        }


        if(IsKeyDown(KEY_G)) {
            DrawTexture(keybindsImg,640 - keybindsImg.width / 2,50,WHITE);
        }

        EndDrawing();
    }  

    CloseWindow();

    CloseAudioDevice();
    

    delete player1;
    delete player2;

    return 0;
      
}  
 
