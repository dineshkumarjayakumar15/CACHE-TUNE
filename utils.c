
// utils.c
#include "utils.h"
#include <stdio.h>
#include <windows.h>

void clearScreen() {
    system("cls");
}

void sleep_ms(int milliseconds) {
    Sleep(milliseconds);
}

void printHeader() {
    printf("==========================================================\n");
    printf("               CacheTune - Music Cache Simulator         \n");
    printf("          Operating System - Memory Management Project   \n");
    printf("==========================================================\n");
}
