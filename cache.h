#ifndef CACHE_H
#define CACHE_H

#include "songs.h"

typedef struct Node {
    int songId;
    struct Node* prev;
    struct Node* next;
} Node;

typedef struct {
    int capacity;
    int currentSize;
    Node* head;
    Node* tail;
    Node* map[MAX_SONGS];
    int hitCount;
    int missCount;
} Cache;

void initCache(Cache* cache, int capacity);
void playSong(Cache* cache, int songId);
void displayCache(Cache* cache);
void printStatistics(Cache* cache);

// 🔥 NEW
void saveCache(Cache* cache);
void loadCache(Cache* cache);

#endif