#include "cache.h"
#include <stdio.h>
#include <stdlib.h>

void initCache(Cache* cache, int capacity) {
    cache->capacity = capacity;
    cache->currentSize = 0;
    cache->head = NULL;
    cache->tail = NULL;
    cache->hitCount = 0;
    cache->missCount = 0;

    for(int i = 0; i < MAX_SONGS; i++) {
        cache->map[i] = NULL;
    }
}

void removeNode(Cache* cache, Node* node) {
    if(node->prev) node->prev->next = node->next;
    else cache->head = node->next;

    if(node->next) node->next->prev = node->prev;
    else cache->tail = node->prev;
}

void moveToFront(Cache* cache, Node* node) {
    removeNode(cache, node);

    node->next = cache->head;
    node->prev = NULL;

    if(cache->head) cache->head->prev = node;
    cache->head = node;

    if(cache->tail == NULL) cache->tail = node;
}

void addToCache(Cache* cache, int songId) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->songId = songId;
    node->prev = NULL;
    node->next = cache->head;

    if(cache->head) cache->head->prev = node;
    cache->head = node;

    if(cache->tail == NULL) cache->tail = node;

    cache->map[songId] = node;
    cache->currentSize += songDatabase[songId].size;
}

void evictLRU(Cache* cache) {
    if(cache->tail == NULL) return;

    Node* lru = cache->tail;
    int id = lru->songId;

    printf("Evicting: %s\n", songDatabase[id].name);

    removeNode(cache, lru);
    cache->map[id] = NULL;
    cache->currentSize -= songDatabase[id].size;

    free(lru);
}

int isInCache(Cache* cache, int id) {
    return cache->map[id] != NULL;
}

void playSong(Cache* cache, int songId) {
    Song* song = getSongById(songId);
    if(song == NULL) {
        printf("Invalid Song ID\n");
        return;
    }

    printf("\n▶ Playing: %s - %s\n", song->name, song->artist);

    if(isInCache(cache, songId)) {
        printf("[CACHE HIT]\n");
        cache->hitCount++;
        moveToFront(cache, cache->map[songId]);
    } else {
        printf("[CACHE MISS]\n");
        cache->missCount++;

        if(cache->currentSize + song->size > cache->capacity) {
            evictLRU(cache);
        }

        addToCache(cache, songId);
    }
}

void displayCache(Cache* cache) {
    printf("\n=== Cache State ===\n");

    Node* temp = cache->head;
    if(temp == NULL) {
        printf("Cache is empty\n");
        return;
    }

    while(temp) {
        int id = temp->songId;
        printf("%s\n", songDatabase[id].name);
        temp = temp->next;
    }
}

void printStatistics(Cache* cache) {
    printf("\nHits: %d | Misses: %d\n", cache->hitCount, cache->missCount);
}

/////////////////////////////////////////////////
// 🔥 PERSISTENCE (IMPORTANT PART)
/////////////////////////////////////////////////

void saveCache(Cache* cache) {
    FILE *fp = fopen("cache_state.txt", "w");
    if(fp == NULL) return;

    fprintf(fp, "%d %d %d\n", cache->currentSize, cache->hitCount, cache->missCount);

    Node* temp = cache->head;
    while(temp) {
        fprintf(fp, "%d ", temp->songId);
        temp = temp->next;
    }

    fclose(fp);
}

void loadCache(Cache* cache) {
    FILE *fp = fopen("cache_state.txt", "r");

    if(fp == NULL) return;

    initCache(cache, 50);

    fscanf(fp, "%d %d %d", &cache->currentSize, &cache->hitCount, &cache->missCount);

    int id;
    while(fscanf(fp, "%d", &id) != EOF) {
        addToCache(cache, id);
    }

    fclose(fp);
}