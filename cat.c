#include "kitty.h"

void init_cat(Cat* cat, const char* name) {
    strncpy(cat->name, name, sizeof(cat->name) - 1);
    cat->name[sizeof(cat->name) - 1] = '\0';
    cat->state = STATE_AWAKE;
    cat->happiness = 70;
    cat->hunger = 50;
    cat->energy = 80;
    cat->cleanliness = 90;
    cat->last_update = time(NULL);
}

void update_cat_stats(Cat* cat) {
    time_t current_time = time(NULL);
    int time_diff = (int)(current_time - cat->last_update);
    
    if (time_diff > 0) {
        cat->hunger = (cat->hunger + time_diff * 2) > 100 ? 100 : cat->hunger + time_diff * 2;
        cat->cleanliness = (cat->cleanliness - time_diff) < 0 ? 0 : cat->cleanliness - time_diff;
        
        if (cat->state != STATE_SLEEPING) {
            cat->energy = (cat->energy - time_diff) < 0 ? 0 : cat->energy - time_diff;
        }
        
        if (cat->hunger > 80) {
            cat->happiness = (cat->happiness - time_diff * 2) < 0 ? 0 : cat->happiness - time_diff * 2;
        }
        if (cat->energy < 20) {
            cat->happiness = (cat->happiness - time_diff) < 0 ? 0 : cat->happiness - time_diff;
        }
        
        cat->last_update = current_time;
    }
}

void auto_state_transition(Cat* cat) {
    if (cat->energy < 30 && cat->state != STATE_SLEEPING) {
        cat->state = STATE_SLEEPING;
        return;
    }
    
    if (cat->state == STATE_SLEEPING && cat->energy > 80) {
        cat->state = STATE_AWAKE;
        return;
    }
    
    if (cat->hunger > 80 && cat->state != STATE_EATING) {
        cat->state = STATE_AWAKE;
        return;
    }
    
    if (cat->cleanliness < 40 && cat->state != STATE_GROOMING) {
        cat->state = STATE_GROOMING;
        return;
    }
    
    if (cat->state == STATE_GROOMING && cat->cleanliness > 80) {
        cat->state = STATE_AWAKE;
        return;
    }
    
    if (cat->happiness > 80 && cat->energy > 60 && rand() % 100 < 20) {
        cat->state = STATE_PURRING;
        return;
    }
    
    if (cat->energy > 70 && rand() % 100 < 15) {
        cat->state = STATE_PLAYING;
        return;
    }
    
    if (rand() % 100 < 10) {
        cat->state = STATE_HUNTING;
        return;
    }
    
    if (cat->state == STATE_PURRING || cat->state == STATE_PLAYING || cat->state == STATE_HUNTING) {
        if (rand() % 100 < 30) {
            cat->state = STATE_AWAKE;
        }
    }
}

void update_cat(Cat* cat) {
    update_cat_stats(cat);
    auto_state_transition(cat);
    
    if (cat->state == STATE_SLEEPING) {
        cat->energy = (cat->energy + 5) > 100 ? 100 : cat->energy + 5;
    }
    if (cat->state == STATE_GROOMING) {
        cat->cleanliness = (cat->cleanliness + 3) > 100 ? 100 : cat->cleanliness + 3;
    }
}

void handle_command(Cat* cat, const char* command) {
    if (strcmp(command, "p") == 0 || strcmp(command, "pet") == 0) {
        cat->happiness = (cat->happiness + 15) > 100 ? 100 : cat->happiness + 15;
        if (cat->state == STATE_AWAKE || cat->state == STATE_PURRING) {
            cat->state = STATE_PURRING;
        }
        printf("\nYou pet %s gently. %s seems happy!\n", cat->name, cat->name);
    }
    else if (strcmp(command, "f") == 0 || strcmp(command, "feed") == 0) {
        if (cat->hunger > 20) {
            cat->hunger = (cat->hunger - 30) < 0 ? 0 : cat->hunger - 30;
            cat->happiness = (cat->happiness + 10) > 100 ? 100 : cat->happiness + 10;
            cat->state = STATE_EATING;
            printf("\nYou give %s some delicious food!\n", cat->name);
        } else {
            printf("\n%s doesn't seem hungry right now.\n", cat->name);
        }
    }
    else if (strcmp(command, "play") == 0) {
        if (cat->energy > 30) {
            cat->energy = (cat->energy - 20) < 0 ? 0 : cat->energy - 20;
            cat->happiness = (cat->happiness + 20) > 100 ? 100 : cat->happiness + 20;
            cat->cleanliness = (cat->cleanliness - 10) < 0 ? 0 : cat->cleanliness - 10;
            cat->state = STATE_PLAYING;
            printf("\nYou play with %s! So much fun!\n", cat->name);
        } else {
            printf("\n%s is too tired to play right now.\n", cat->name);
        }
    }
    else if (strcmp(command, "g") == 0 || strcmp(command, "groom") == 0) {
        if (cat->cleanliness < 90) {
            cat->cleanliness = (cat->cleanliness + 20) > 100 ? 100 : cat->cleanliness + 20;
            cat->happiness = (cat->happiness + 5) > 100 ? 100 : cat->happiness + 5;
            cat->state = STATE_GROOMING;
            printf("\nYou help %s get clean and tidy!\n", cat->name);
        } else {
            printf("\n%s is already very clean!\n", cat->name);
        }
    }
    else if (strcmp(command, "w") == 0 || strcmp(command, "wait") == 0) {
        printf("\nYou wait and watch %s...\n", cat->name);
        sleep(2);
    }
    else if (strcmp(command, "q") == 0 || strcmp(command, "quit") == 0) {
        printf("\nGoodbye! Thanks for taking care of %s!\n", cat->name);
        exit(0);
    }
    else {
        printf("\nUnknown command. Try: [p]et, [f]eed, [play], [g]room, [w]ait, [q]uit\n");
    }
    
    printf("Press Enter to continue...");
    getchar();
}