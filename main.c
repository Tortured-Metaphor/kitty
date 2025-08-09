#include "kitty.h"

int main(int argc, char* argv[]) {
    Cat cat;
    char command[32];
    char cat_name[32] = "Whiskers";
    int loaded = 0;
    
    srand(time(NULL));
    
    if (argc > 1) {
        strncpy(cat_name, argv[1], sizeof(cat_name) - 1);
        cat_name[sizeof(cat_name) - 1] = '\0';
    }
    
    printf("=== Welcome to Virtual Kitty Simulator! ===\n\n");
    printf("Would you like to:\n");
    printf("1. Start a new game\n");
    printf("2. Load saved game\n");
    printf("Enter choice (1 or 2): ");
    
    char choice[10];
    if (fgets(choice, sizeof(choice), stdin) != NULL) {
        if (choice[0] == '2') {
            loaded = load_game(&cat);
            if (loaded) {
                printf("Save game loaded successfully!\n");
                printf("Welcome back to caring for %s!\n", cat.name);
            } else {
                printf("No save file found. Starting new game...\n");
            }
        }
    }
    
    if (!loaded) {
        init_cat(&cat, cat_name);
        printf("\nMeet your new companion: %s!\n", cat.name);
        printf("Take good care of your kitty by feeding, petting, and playing!\n");
        printf("\n🎯 GAME OBJECTIVES:\n");
        printf("  • Keep %s happy for 10 consecutive days + collect 5 toys\n", cat.name);
        printf("  • OR reach 1000 points as a senior cat\n");
        printf("  • Don't let health drop to 0!\n");
    }
    
    printf("\nPress Enter to start...");
    getchar();
    
    while (1) {
        update_cat(&cat);
        display_cat(&cat);
        
        if (fgets(command, sizeof(command), stdin) != NULL) {
            command[strcspn(command, "\n")] = 0;
            
            if (strlen(command) > 0) {
                handle_command(&cat, command);
            }
        }
    }
    
    return 0;
}