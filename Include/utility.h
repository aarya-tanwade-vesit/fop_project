#ifndef UTILITY_H
#define UTILITY_H

#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

void clearScreen(void);
void pauseScreen(void);
void sleep_ms(int milliseconds);

int getIntInput(void);
char getCharInput(void);

void loadingAnimation(int durationMs);
void spinner(int durationMs);

#endif
