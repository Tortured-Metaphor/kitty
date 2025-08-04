#include "kitty.h"

int main(int argc, char* argv[]) {
    Cat cat;
    char command[32];
    char cat_name[32] = "Whiskers";
    
    srand(time(NULL));
    
    if (argc > 1) {
        strncpy(cat_name, argv[1], sizeof(cat_name) - 1);
        cat_name[sizeof(cat_name) - 1] = '\0';
    }
    
    init_cat(&cat, cat_name);
    
    printf("=== Welcome to Virtual Kitty Simulator! ===\n");
    printf("Meet your new companion: %s!\n", cat.name);
    printf("Take good care of your kitty by feeding, petting, and playing!\n");
    printf("Press Enter to start...");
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