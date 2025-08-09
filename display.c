#include "kitty.h"

void clear_screen(void) {
    printf("\033[2J\033[H");
}

void display_cat_art(CatState state) {
    switch (state) {
        case STATE_SLEEPING:
            printf("         /\\_/\\  \n");
            printf("        ( -.- ) \n");
            printf("         > ^ <  \n");
            printf("        /     \\ \n");
            printf("       (  zzz  )\n");
            printf("        \\     / \n");
            printf("         -----  \n");
            break;
        
        case STATE_AWAKE:
            printf("         /\\_/\\  \n");
            printf("        ( o.o ) \n");
            printf("         > ^ <  \n");
            printf("        /     \\ \n");
            printf("       (       )\n");
            printf("        \\     / \n");
            printf("         -----  \n");
            break;
        
        case STATE_PURRING:
            printf("         /\\_/\\  \n");
            printf("        ( ^.^ ) \n");
            printf("         > ^ <  \n");
            printf("        /     \\ \n");
            printf("       ( ♪ ♫ ♪ )\n");
            printf("        \\     / \n");
            printf("         -----  \n");
            break;
        
        case STATE_EATING:
            printf("         /\\_/\\  \n");
            printf("        ( o_o ) \n");
            printf("         > ^ <  \n");
            printf("        /     \\ \n");
            printf("       ( nom nom)\n");
            printf("        \\     / \n");
            printf("         -----  \n");
            break;
        
        case STATE_PLAYING:
            printf("         /\\_/\\  \n");
            printf("        ( >:3 ) \n");
            printf("         > ^ <  \n");
            printf("        /  \\  \\ \n");
            printf("       ( pounce!)\n");
            printf("        \\     / \n");
            printf("         -----  \n");
            break;
        
        case STATE_GROOMING:
            printf("         /\\_/\\  \n");
            printf("        ( -_- ) \n");
            printf("         > ^ <  \n");
            printf("        /     \\ \n");
            printf("       (  lick )\n");
            printf("        \\     / \n");
            printf("         -----  \n");
            break;
        
        case STATE_HUNTING:
            printf("         /\\_/\\  \n");
            printf("        ( O.O ) \n");
            printf("         > ^ <  \n");
            printf("        /     \\ \n");
            printf("       ( stalk! )\n");
            printf("        \\     / \n");
            printf("         -----  \n");
            break;
    }
}

void display_status_bar(Cat* cat) {
    printf("\n┌──────────────────────────────────────────┐\n");
    printf("│ %s's Status:                          │\n", cat->name);
    printf("│ Happiness: ");
    for (int i = 0; i < 10; i++) {
        if (i < cat->happiness / 10) printf("♥");
        else printf("♡");
    }
    printf(" %3d%%  │\n", cat->happiness);
    
    printf("│ Hunger:    ");
    for (int i = 0; i < 10; i++) {
        if (i < cat->hunger / 10) printf("🍽");
        else printf("○");
    }
    printf(" %3d%%  │\n", cat->hunger);
    
    printf("│ Energy:    ");
    for (int i = 0; i < 10; i++) {
        if (i < cat->energy / 10) printf("⚡");
        else printf("○");
    }
    printf(" %3d%%  │\n", cat->energy);
    
    printf("│ Clean:     ");
    for (int i = 0; i < 10; i++) {
        if (i < cat->cleanliness / 10) printf("✨");
        else printf("○");
    }
    printf(" %3d%%  │\n", cat->cleanliness);
    
    printf("│ Health:    ");
    for (int i = 0; i < 10; i++) {
        if (i < cat->health / 10) printf("💚");
        else printf("○");
    }
    printf(" %3d%%  │\n", cat->health);
    
    printf("│ Score: %4d | Age: %2d days | Toys: %2d    │\n", cat->score, cat->age_days, cat->toys_collected);
    
    const char* stage_str;
    switch (cat->life_stage) {
        case STAGE_KITTEN: stage_str = "🐱 Kitten"; break;
        case STAGE_ADULT: stage_str = "🐈 Adult"; break;
        case STAGE_SENIOR: stage_str = "🐈‍⬛ Senior"; break;
        default: stage_str = "Unknown"; break;
    }
    printf("│ Life Stage: %-20s       │\n", stage_str);
    
    if (cat->consecutive_happy_days > 0) {
        printf("│ Happy Streak: %d days 🎉                │\n", cat->consecutive_happy_days);
    }
    
    printf("└──────────────────────────────────────────┘\n");
}

void display_state_message(Cat* cat) {
    switch (cat->state) {
        case STATE_SLEEPING:
            printf("\n%s is sleeping peacefully... zzz\n", cat->name);
            break;
        case STATE_AWAKE:
            printf("\n%s is looking around curiously.\n", cat->name);
            break;
        case STATE_PURRING:
            printf("\n%s is purring contentedly! ♪♫♪\n", cat->name);
            break;
        case STATE_EATING:
            printf("\n%s is enjoying a delicious meal! nom nom\n", cat->name);
            break;
        case STATE_PLAYING:
            printf("\n%s is feeling playful and energetic!\n", cat->name);
            break;
        case STATE_GROOMING:
            printf("\n%s is grooming and cleaning up.\n", cat->name);
            break;
        case STATE_HUNTING:
            printf("\n%s is stalking something interesting...\n", cat->name);
            break;
    }
}

void display_cat(Cat* cat) {
    clear_screen();
    printf("=== Virtual Kitty Simulator ===\n\n");
    display_cat_art(cat->state);
    display_state_message(cat);
    display_status_bar(cat);
    
    if (cat->game_status != GAME_RUNNING) {
        display_game_over(cat);
        exit(0);
    }
    
    printf("\n🎯 Goals: 10 happy days + 5 toys OR 1000 points as senior\n");
    printf("\nCommands: [p]et, [f]eed, [play], [g]room, [w]ait\n");
    printf("          [a]chievements, [s]ave, [q]uit\n");
    printf("Enter command: ");
    fflush(stdout);
}