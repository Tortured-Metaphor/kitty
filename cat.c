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
    
    cat->life_stage = STAGE_KITTEN;
    cat->age_days = 0;
    cat->score = 0;
    cat->toys_collected = 0;
    cat->times_played = 0;
    cat->times_fed = 0;
    cat->times_groomed = 0;
    cat->times_petted = 0;
    cat->consecutive_happy_days = 0;
    cat->health = 100;
    cat->game_status = GAME_RUNNING;
    cat->game_start_time = time(NULL);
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
    
    time_t current_time = time(NULL);
    int game_time = (int)(current_time - cat->game_start_time);
    cat->age_days = game_time / 60;
    
    if (cat->age_days >= 3 && cat->age_days < 10) {
        cat->life_stage = STAGE_ADULT;
    } else if (cat->age_days >= 10) {
        cat->life_stage = STAGE_SENIOR;
    }
    
    if (cat->happiness > 80) {
        cat->consecutive_happy_days++;
        cat->score += 5;
    } else {
        cat->consecutive_happy_days = 0;
    }
    
    if (cat->hunger > 90 || cat->energy < 10 || cat->happiness < 10) {
        cat->health -= 5;
        if (cat->health < 0) cat->health = 0;
    } else if (cat->happiness > 70 && cat->hunger < 50 && cat->energy > 50) {
        cat->health = (cat->health + 2) > 100 ? 100 : cat->health + 2;
    }
    
    if (rand() % 100 < 5) {
        handle_random_event(cat);
    }
    
    check_game_status(cat);
}

void handle_command(Cat* cat, const char* command) {
    if (strcmp(command, "p") == 0 || strcmp(command, "pet") == 0) {
        cat->happiness = (cat->happiness + 15) > 100 ? 100 : cat->happiness + 15;
        cat->times_petted++;
        cat->score += 5;
        if (cat->state == STATE_AWAKE || cat->state == STATE_PURRING) {
            cat->state = STATE_PURRING;
        }
        printf("\nYou pet %s gently. %s seems happy!\n", cat->name, cat->name);
    }
    else if (strcmp(command, "f") == 0 || strcmp(command, "feed") == 0) {
        if (cat->hunger > 20) {
            cat->hunger = (cat->hunger - 30) < 0 ? 0 : cat->hunger - 30;
            cat->happiness = (cat->happiness + 10) > 100 ? 100 : cat->happiness + 10;
            cat->times_fed++;
            cat->score += 10;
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
            cat->times_played++;
            cat->score += 15;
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
            cat->times_groomed++;
            cat->score += 8;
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
    else if (strcmp(command, "a") == 0 || strcmp(command, "achievements") == 0) {
        display_achievements(cat);
        return;
    }
    else if (strcmp(command, "s") == 0 || strcmp(command, "save") == 0) {
        save_game(cat);
    }
    else if (strcmp(command, "q") == 0 || strcmp(command, "quit") == 0) {
        printf("\nWould you like to save before quitting? (y/n): ");
        char response[10];
        if (fgets(response, sizeof(response), stdin) != NULL) {
            if (response[0] == 'y' || response[0] == 'Y') {
                save_game(cat);
            }
        }
        printf("\nGoodbye! Thanks for taking care of %s!\n", cat->name);
        exit(0);
    }
    else {
        printf("\nUnknown command. Try: [p]et, [f]eed, [play], [g]room, [w]ait, [a]chievements, [s]ave, [q]uit\n");
    }
    
    printf("Press Enter to continue...");
    getchar();
}

void check_game_status(Cat* cat) {
    if (cat->health <= 0) {
        cat->game_status = GAME_LOST;
        return;
    }
    
    if (cat->consecutive_happy_days >= 10 && cat->toys_collected >= 5) {
        cat->game_status = GAME_WON;
        return;
    }
    
    if (cat->life_stage == STAGE_SENIOR && cat->score >= 1000) {
        cat->game_status = GAME_WON;
        return;
    }
}

void handle_random_event(Cat* cat) {
    int event = rand() % 6;
    
    switch(event) {
        case 0:
            printf("\n🦋 A butterfly flies by! %s is fascinated!\n", cat->name);
            cat->happiness += 10;
            cat->state = STATE_HUNTING;
            break;
        case 1:
            printf("\n🎁 %s found a toy mouse!\n", cat->name);
            cat->toys_collected++;
            cat->happiness += 15;
            cat->score += 20;
            break;
        case 2:
            printf("\n☀️ A warm sunbeam appears. Perfect for napping!\n");
            cat->energy += 10;
            cat->state = STATE_SLEEPING;
            break;
        case 3:
            printf("\n🪶 %s found a feather to play with!\n", cat->name);
            cat->toys_collected++;
            cat->state = STATE_PLAYING;
            cat->score += 15;
            break;
        case 4:
            printf("\n💤 %s had a wonderful dream!\n", cat->name);
            if (cat->state == STATE_SLEEPING) {
                cat->happiness += 20;
                cat->energy += 15;
            }
            break;
        case 5:
            printf("\n🐦 Birds are chirping outside. %s is alert!\n", cat->name);
            cat->state = STATE_HUNTING;
            break;
    }
    
    printf("Press Enter to continue...");
    getchar();
}

void save_game(Cat* cat) {
    FILE* file = fopen("kitty_save.dat", "wb");
    if (file) {
        fwrite(cat, sizeof(Cat), 1, file);
        fclose(file);
        printf("\n💾 Game saved successfully!\n");
    } else {
        printf("\n❌ Failed to save game!\n");
    }
}

int load_game(Cat* cat) {
    FILE* file = fopen("kitty_save.dat", "rb");
    if (file) {
        fread(cat, sizeof(Cat), 1, file);
        fclose(file);
        cat->last_update = time(NULL);
        return 1;
    }
    return 0;
}

void display_achievements(Cat* cat) {
    clear_screen();
    printf("=== %s's Achievements ===\n\n", cat->name);
    
    printf("📊 Statistics:\n");
    printf("   Age: %d days (", cat->age_days);
    switch(cat->life_stage) {
        case STAGE_KITTEN: printf("Kitten"); break;
        case STAGE_ADULT: printf("Adult"); break;
        case STAGE_SENIOR: printf("Senior"); break;
    }
    printf(")\n");
    printf("   Score: %d points\n", cat->score);
    printf("   Health: %d%%\n", cat->health);
    printf("   Toys Collected: %d\n", cat->toys_collected);
    printf("   Times Fed: %d\n", cat->times_fed);
    printf("   Times Petted: %d\n", cat->times_petted);
    printf("   Times Played: %d\n", cat->times_played);
    printf("   Times Groomed: %d\n", cat->times_groomed);
    printf("   Happy Days Streak: %d\n\n", cat->consecutive_happy_days);
    
    printf("🏆 Achievements:\n");
    if (cat->toys_collected >= 5) 
        printf("   ✅ Toy Collector - Found 5+ toys\n");
    if (cat->times_fed >= 10) 
        printf("   ✅ Well Fed - Fed 10+ times\n");
    if (cat->times_petted >= 20) 
        printf("   ✅ Loved - Petted 20+ times\n");
    if (cat->times_played >= 15) 
        printf("   ✅ Playful - Played 15+ times\n");
    if (cat->consecutive_happy_days >= 5) 
        printf("   ✅ Happy Cat - 5+ consecutive happy days\n");
    if (cat->life_stage >= STAGE_ADULT) 
        printf("   ✅ Growing Up - Reached adulthood\n");
    if (cat->score >= 500) 
        printf("   ✅ High Score - Reached 500+ points\n");
    
    printf("\n🎯 Goals:\n");
    printf("   • Keep %s happy for 10 consecutive days\n", cat->name);
    printf("   • Collect 5 toys\n");
    printf("   • Reach 1000 points as a senior cat\n");
    printf("   • Maintain health above 50%%\n");
    
    printf("\nPress Enter to return...");
    getchar();
}

void display_game_over(Cat* cat) {
    clear_screen();
    
    if (cat->game_status == GAME_WON) {
        printf("🎉🎉🎉 CONGRATULATIONS! 🎉🎉🎉\n\n");
        printf("You've successfully raised %s!\n", cat->name);
        printf("Your cat lived a happy and fulfilling life!\n\n");
    } else {
        printf("😢 GAME OVER 😢\n\n");
        printf("Unfortunately, %s's health declined too much.\n", cat->name);
        printf("Virtual pets need constant care and attention.\n\n");
    }
    
    printf("Final Statistics:\n");
    printf("   Final Score: %d\n", cat->score);
    printf("   Age: %d days\n", cat->age_days);
    printf("   Toys Collected: %d\n", cat->toys_collected);
    printf("   Happy Days Streak: %d\n", cat->consecutive_happy_days);
    
    printf("\nThank you for playing!\n");
}