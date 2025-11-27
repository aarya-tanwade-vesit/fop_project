// colors.c - Color function implementations

#include "colors.h"

void enableColors(void) {
    #ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode)) {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
    #endif
} 

void printSuccess(const char* text) {
    printf("%s%s%s", GREEN, text, RESET);
}

void printError(const char* text) {
    printf("%s%s%s", RED, text, RESET);
}

void printWelcomeScreen(const char* text) {
    printf("%s%s%s", MAGENTA, text, RESET);
}

void printTitle(const char* text) {
    printf("%s%s%s%s", CYAN, BOLD, text, RESET);
}

void printDisplay(const char* text) {
    printf("%s%s%s", MAGENTA, text, RESET);
}