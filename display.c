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
    printf("                    │\n");
    
    printf("│ Hunger:    ");
    for (int i = 0; i < 10; i++) {
        if (i < cat->hunger / 10) printf("🍽");
        else printf("○");
    }
    printf("                    │\n");
    
    printf("│ Energy:    ");
    for (int i = 0; i < 10; i++) {
        if (i < cat->energy / 10) printf("⚡");
        else printf("○");
    }
    printf("                    │\n");
    
    printf("│ Clean:     ");
    for (int i = 0; i < 10; i++) {
        if (i < cat->cleanliness / 10) printf("✨");
        else printf("○");
    }
    printf("                    │\n");
    printf("└──────────────────────────────────────────┘\n");
}

void display_state_message(CatState state) {
    switch (state) {
        case STATE_SLEEPING:
            printf("\n%s is sleeping peacefully... zzz\n", "Kitty");
            break;
        case STATE_AWAKE:
            printf("\n%s is looking around curiously.\n", "Kitty");
            break;
        case STATE_PURRING:
            printf("\n%s is purring contentedly! ♪♫♪\n", "Kitty");
            break;
        case STATE_EATING:
            printf("\n%s is enjoying a delicious meal! nom nom\n", "Kitty");
            break;
        case STATE_PLAYING:
            printf("\n%s is feeling playful and energetic!\n", "Kitty");
            break;
        case STATE_GROOMING:
            printf("\n%s is grooming and cleaning up.\n", "Kitty");
            break;
        case STATE_HUNTING:
            printf("\n%s is stalking something interesting...\n", "Kitty");
            break;
    }
}

void display_cat(Cat* cat) {
    clear_screen();
    printf("=== Virtual Kitty Simulator ===\n\n");
    display_cat_art(cat->state);
    display_state_message(cat->state);
    display_status_bar(cat);
    
    printf("\nCommands: [p]et, [f]eed, [play], [g]room, [w]ait, [q]uit\n");
    printf("Enter command: ");
    fflush(stdout);
}