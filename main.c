#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "cache.h"
#include "songs.h"

int main(int argc, char *argv[]) {

    Cache cache;

    initSongDatabase();
    initCache(&cache, 50);

    // 🔥 LOAD PREVIOUS CACHE
    loadCache(&cache);

    if (argc < 2) {
        printf("No command\n");
        return 1;
    }

    if (strcmp(argv[1], "play") == 0) {
        int id = atoi(argv[2]);
        playSong(&cache, id);
    }

    else if (strcmp(argv[1], "cache") == 0) {
        displayCache(&cache);
        printStatistics(&cache);
    }

    else if (strcmp(argv[1], "songs") == 0) {
        displayAllSongs();
    }

    else if (strcmp(argv[1], "demo") == 0) {
        playSong(&cache, 1);
        playSong(&cache, 2);
        playSong(&cache, 1);
        playSong(&cache, 3);
        playSong(&cache, 2);
        displayCache(&cache);
        printStatistics(&cache);
    }

    else {
        printf("Invalid command\n");
    }

    // 🔥 SAVE CACHE AFTER EVERY RUN
    saveCache(&cache);

    return 0;
}