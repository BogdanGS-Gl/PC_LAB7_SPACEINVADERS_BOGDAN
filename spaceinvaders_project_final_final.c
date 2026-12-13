#include <stdlib.h>
#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <time.h>
// attributes ------------------------------------
#define GAME_SPEED 5
#define W 40
#define H 20
// ideal 40 x 20 screen size; bigger values result in graphical bugs.
#define W_LIMIT_LEFT 2
#define W_LIMIT_RIGHT (W-3)
#define H_LIMIT_DOWN (H-2)
#define H_LIMIT_UP 1
#define ENEMY_BORDER (3*H/4) // you may change from 3/4 to any fractional value!
#define ENEMY_ROWS 3
#define PROP 4 // change this to change enemy per row
#define ENEMY_PER_ROW ((W_LIMIT_RIGHT-W_LIMIT_LEFT)/PROP)//
#define ENEMY_AMOUNT (ENEMY_ROWS*ENEMY_PER_ROW)
#define ENEMY_COL_GAP 2
#define ENEMY_ROW_GAP 2
// --- 1 is every frame 10 is every 10th frame.. etc.
#define ENEMY_AGGRO 50
#define ENEMY_SPEED 4
#define BEAM_MOVEMENT_SPEED 2
#define BEAM_SHOOT_COOLDOWN 5
#define BEAM_NERF 4
#define MAX_BEAMS (H/BEAM_NERF)   // shared among player and enemy beams
#define I_FRAMES 100


// -------------------------------------------------------------------
// objects -------------------------------------------------------------
typedef struct Screen {
    char pixels[H][W+1];
} Screen;

typedef struct Player {
    int x;
    int y;
    char avatar;
    int lives;
    int invincible;
    
} Player;
typedef struct Beam {
    int x;
    int y;
    int alive;
    int evilness;   // 0 = player beam, 1 = enemy beam
} Beam;

typedef struct Enemy{
    int x;
    int y;
    char avatar;
    int alive;
} Enemy;

// -----------------------------------------------------------
// functions ------------------------------------------------

// -------------- stuff needed to get rid of input cursor & display screen properly
void go_top(void){       
    COORD c = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void hide_cursor(void){
    CONSOLE_CURSOR_INFO info = {100, FALSE};
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}
//---------------------
void clear_screen(Screen *screen){
    for(int i = 0; i < H; i++){
        for(int j = 0; j < W; j++){
            if(j == W_LIMIT_LEFT-1 || j == W_LIMIT_RIGHT+1 || j == W_LIMIT_LEFT-2 || j == W_LIMIT_RIGHT+2) screen->pixels[i][j] = '|';
            else if(i == H_LIMIT_DOWN+1 || i == H_LIMIT_UP-1) screen->pixels[i][j] = '_';
            else screen->pixels[i][j] = ' ';
        }
        screen->pixels[i][W] = '\0';
    }
}
void draw_enemy_border(Screen *screen){
    for(int i = W_LIMIT_LEFT; i <= W_LIMIT_RIGHT; i++){
        screen->pixels[ENEMY_BORDER][i] = '#';
    }
}
void print_screen(Screen screen){
    for(int i = 0; i < H; i++){
        for(int j = 0; j < W; j++){
            printf("%c", screen.pixels[i][j]);
        }
        printf("\n");
    }
}


void draw_player(Screen *screen, Player player){
    screen->pixels[player.y][player.x] = player.avatar;
}

void update_beam(Beam *beams){
    if(beams->alive){
        if(!beams->evilness) beams->y--;
        else beams->y++;
        if(beams->y < H_LIMIT_UP || beams->y > H_LIMIT_DOWN) beams->alive = 0; 
    }
}

void draw_beam(Screen *screen, Beam beams){
    if(beams.alive) screen->pixels[beams.y][beams.x] = beams.evilness ? '0' : '1';
}
void get_input(Player *player, int *game_state, Screen *screen, Beam *beams){
    if(_kbhit()){
        char k = _getch();
        if(k == 'a' && player->x > W_LIMIT_LEFT) player->x--;
        if(k == 'd' && player->x < W_LIMIT_RIGHT) player->x++;
        if(k == 'q') *game_state = -2;
        if(k == ' '){ 
            for(int i = 0; i < MAX_BEAMS; i++){
                if(!beams[i].alive){
                    beams[i].x = player->x; 
                    beams[i].y = player->y - 1;  
                    beams[i].alive = 1;
                    beams[i].evilness = 0;
                    break;   
                }
            }   
        }
    }      
}
// direction: 1 means right, -1 means left.
int reached_border(int amount, Enemy* enemies, int direction){
    for(int i = 0; i < amount; i++){
        if (enemies[i].alive && ((enemies[i].x == W_LIMIT_RIGHT && direction == 1)||(enemies[i].x == W_LIMIT_LEFT && direction == -1)))
            return 1;
    }
    return 0;
}
void move_enemies(int amount, Enemy* enemies, int *direction){
    if(!reached_border(amount, enemies, *direction)){
        for(int i = 0; i < amount; i++){
            enemies[i].x += *direction;
        }
    }
    else{
        for(int i = 0; i < amount; i++) enemies[i].y++;
        *direction *= -1;
    }
}
void draw_enemies(Screen *screen, Enemy *enemies, int amount){
    for(int i = 0; i < amount; i++){
        if(enemies[i].alive && enemies[i].y < H-1)
            screen->pixels[enemies[i].y][enemies[i].x] = enemies[i].avatar;
    }
}

void enemy_shooter(Enemy *enemies, int aggressor, Beam *beams){
    if(!enemies[aggressor].alive) return;
    for(int i = 0; i < MAX_BEAMS; i++){
        if(!beams[i].alive){
            beams[i].x = enemies[aggressor].x;
            beams[i].y = enemies[aggressor].y + 1;
            beams[i].alive = 1;
            beams[i].evilness = 1;
            break;
        }
    }
}

void check_hits(Beam *beams, Enemy *enemies, int amount, Player *player, int *score, int score_mult){
    for(int i = 0; i < MAX_BEAMS; i++){
        if(!beams[i].alive) continue;
        // evil beams
        if(beams[i].evilness){
            if(!player->invincible && beams[i].x == player->x && beams[i].y == player->y){
                beams[i].alive = 0;
                player->lives--;
                player->invincible = 1;
            }
            continue;
        }
        // friendly beams
        else{
            for(int j = 0; j < amount; j++){
                if(enemies[j].alive && beams[i].x == enemies[j].x && beams[i].y == enemies[j].y){
                    beams[i].alive = 0;
                    enemies[j].alive = 0;
                    *score += 100 * score_mult;
                    break;
                }
            }
        }
        
    }
}

int enemies_reached_border(Enemy *enemies, int amount){
    for(int i = 0; i < amount; i++){
        if(enemies[i].alive && enemies[i].y == ENEMY_BORDER) return 1;
    }
    return 0;
}
int check_game_state(Enemy *enemies, int amount, Player player){
    // check if every enemy dead
    int enemies_alive = 0;
    for(int i = 0; i < amount; i++){
        if(enemies[i].alive){
            enemies_alive++;
            break;
        }
    }
    if(!enemies_alive) return 1;

    if(player.lives == 0 || enemies_reached_border(enemies, amount)) return -1;
    

    return 0;
}
void display_score(int score, int game_state){
    printf("\n");
    if(game_state == 1) printf("You won!!! Moving onto the next level.. \n");
    else printf("Well, you lost. Better luck next time! \n");
    printf("%d points", score);
}

void set_difficulty(int level, int* enemy_per_row, int* proportion, int* enemy_speed, int* enemy_aggression, int* score_mult){
    if(level > 1){
        *score_mult += 1;
        *enemy_aggression -=10;
        *proportion -= 1;
        if(*proportion < 2) *proportion = 2;
        *enemy_per_row = (W_LIMIT_RIGHT-W_LIMIT_LEFT)/ *proportion;
        *enemy_speed -= 1;
        
        if(*enemy_aggression < 10) *enemy_aggression = 8;
        if(*enemy_speed < 1) *enemy_speed = 1;
    }
}
// ------------------------------------------------------------------------
int main()
{
    srand(time(NULL));
    int level = 1;
    int score = 0;
    int score_mult = 1;
    int enemy_aggression = ENEMY_AGGRO;
    int enemy_per_row = ENEMY_PER_ROW;
    int proportion = PROP;
    int enemy_speed = ENEMY_SPEED;
    int game_state = 0;
    int i_frame = 0;
    // run game loop
    while(game_state >= 0){
    game_state = 0;
    Player player = {W/2, H-2, 'W', 3, 0};
    Beam beams[MAX_BEAMS] = {0};
    Screen screen;
    set_difficulty(level, &enemy_per_row, &proportion, &enemy_speed, &enemy_aggression, &score_mult);
    int enemy_amount = ENEMY_ROWS * enemy_per_row;
    Enemy *enemies = calloc(enemy_amount, sizeof(Enemy));
    
    
    int enemy_direction = 1;
    for(int i = 0; i < ENEMY_ROWS; i++){
        for(int j = 0; j < enemy_per_row; j++){
            int enemy_placement = i * enemy_per_row + j;
            enemies[enemy_placement].x = W_LIMIT_LEFT + j * ENEMY_COL_GAP;
            enemies[enemy_placement].y = H_LIMIT_UP + i * ENEMY_ROW_GAP;
            enemies[enemy_placement].avatar = 'M';
            enemies[enemy_placement].alive = 1;
        }
    }
    system("cls"); // clears console to avoid problems
    int frame = 0;
    
    // run round loop
    while(game_state == 0){
    
    hide_cursor();
    clear_screen(&screen);
    draw_enemy_border(&screen);
    
    get_input(&player, &game_state, &screen, beams);
    for(int i = 0; i < MAX_BEAMS; i++){
        if(frame % BEAM_MOVEMENT_SPEED == 0) update_beam(&beams[i]);
        draw_beam(&screen, beams[i]);
    }
    if(frame % enemy_aggression == 0){
        int aggressor = rand() % enemy_amount;
        enemy_shooter(enemies, aggressor, beams);
    } 
    if(frame % enemy_speed == 0) move_enemies(enemy_amount, enemies, &enemy_direction);
    check_hits(beams, enemies, enemy_amount, &player, &score, score_mult);
    if(player.invincible){
        i_frame++;
        if(i_frame % I_FRAMES == 0) {
            player.invincible = 0;
            i_frame = 0;
            player.avatar = 'W';
        }
        else player.avatar = i_frame % 2 == 0 ? ' ' : 'W';

    }
    draw_enemies(&screen, enemies, enemy_amount);
    draw_player(&screen, player);
    if(game_state == -2){
        free(enemies);
        return 0;
    }
    frame++;
    // display screen below
    printf("Level %d // Lives: %d // Score: %d\n", level, player.lives, score);
    print_screen(screen);
    
    game_state = check_game_state(enemies, enemy_amount, player);
    if(game_state != 0){
        display_score(score, game_state);
        fflush(stdout);
        Sleep(2000);   // keep the message up for 2 seconds
        if(game_state == 1){

            level++; 
            
        }

    }
    go_top();
    Sleep(100/GAME_SPEED);
    }
    free(enemies);
    }
    return 0;
}