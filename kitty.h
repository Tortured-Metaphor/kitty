#ifndef KITTY_H
#define KITTY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

typedef enum {
    STATE_SLEEPING,
    STATE_AWAKE,
    STATE_PURRING,
    STATE_EATING,
    STATE_PLAYING,
    STATE_GROOMING,
    STATE_HUNTING
} CatState;

typedef enum {
    STAGE_KITTEN,
    STAGE_ADULT,
    STAGE_SENIOR
} LifeStage;

typedef enum {
    GAME_RUNNING,
    GAME_WON,
    GAME_LOST
} GameStatus;

typedef struct {
    CatState state;
    int happiness;
    int hunger;
    int energy;
    int cleanliness;
    char name[32];
    time_t last_update;
    
    LifeStage life_stage;
    int age_days;
    int score;
    int toys_collected;
    int times_played;
    int times_fed;
    int times_groomed;
    int times_petted;
    int consecutive_happy_days;
    int health;
    GameStatus game_status;
    time_t game_start_time;
} Cat;

void init_cat(Cat* cat, const char* name);
void update_cat(Cat* cat);
void display_cat(Cat* cat);
void handle_command(Cat* cat, const char* command);
void clear_screen(void);
void check_game_status(Cat* cat);
void handle_random_event(Cat* cat);
void save_game(Cat* cat);
int load_game(Cat* cat);
void display_achievements(Cat* cat);
void display_game_over(Cat* cat);

#endif