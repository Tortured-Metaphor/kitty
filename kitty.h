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

typedef struct {
    CatState state;
    int happiness;
    int hunger;
    int energy;
    int cleanliness;
    char name[32];
    time_t last_update;
} Cat;

void init_cat(Cat* cat, const char* name);
void update_cat(Cat* cat);
void display_cat(Cat* cat);
void handle_command(Cat* cat, const char* command);
void clear_screen(void);

#endif