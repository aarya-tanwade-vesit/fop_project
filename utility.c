#include "utility.h"
#include <conio.h>  // For _getch()

void clearScreen(void) {
    system("cls");
}

void pauseScreen(void) {
    printf("\nPress any key to continue...");
    _getch();  
    printf("\n");
}

void sleep_ms(int milliseconds) {
    Sleep(milliseconds);
} //delay function

// Get Integer Input only
int getIntInput(){
    int value;
    if(scanf("%d", &value) != 1 || value <= 0 || value > 999999999){
        printf("Invalid input! Please enter a valid number.\n");
        while(getchar() != '\n');  // Clear input buffer
        return getIntInput();
    }
    return value;
}

// Get Character Input only
char getCharInput(){
    char value;
    fflush(stdin);  // Clear input buffer
    if(scanf(" %c", &value) == 1){  // Space before %c skips whitespace
        return value;
    }
    else{
        printf("Invalid input! Please enter a valid character.\n");
        return getCharInput();
    }
}

// Modern Loading animation
void loadingAnimation(int durationMs){
    int steps = durationMs / 200; // Faster updates
    if(steps <= 0) steps = 1;

    printf("\nProcessing");
    for(int i = 0; i < steps; i++){
        printf(".");
        fflush(stdout);
        sleep_ms(200);
        
        // Reset dots if too long
        if(i % 5 == 4) {
            printf("\b\b\b\b\b     \b\b\b\b\b"); // Erase dots
        }
    }
    printf(" Done!\n");
    sleep_ms(500); // Short pause at end
}

// Spinner animation for menu transitions (Fast & No Text)
void spinner(int durationMs){
    const char spinChars[] = {'/', '-', '\\', '|'};
    int steps = durationMs / 50; // Faster updates (50ms)
    
    printf("\n"); // New line for spinner
    for(int i = 0; i < steps; i++){
        printf("\r%c", spinChars[i % 4]); // \r to overwrite same position
        fflush(stdout);
        sleep_ms(50);
    }
    printf("\r "); // Clear the spinner character
    sleep_ms(100);
}
