#include "songs.h"
#include <stdio.h>

Song songDatabase[MAX_SONGS];
int totalSongs = MAX_SONGS;

void initSongDatabase() {
    songDatabase[0] = (Song){0, "Blinding Lights", "The Weeknd", 8, 200};
    songDatabase[1] = (Song){1, "Levitating", "Dua Lipa", 7, 210};
    songDatabase[2] = (Song){2, "Peaches", "Justin Bieber", 9, 180};
    songDatabase[3] = (Song){3, "Stay", "The Kid LAROI", 6, 150};
    songDatabase[4] = (Song){4, "Heat Waves", "Glass Animals", 8, 240};
    songDatabase[5] = (Song){5, "Save Your Tears", "The Weeknd", 7, 195};
    songDatabase[6] = (Song){6, "Industry Baby", "Lil Nas X", 10, 210};
    songDatabase[7] = (Song){7, "Kiss Me More", "Doja Cat", 8, 250};
    songDatabase[8] = (Song){8, "Good 4 U", "Olivia Rodrigo", 6, 178};
    songDatabase[9] = (Song){9, "Montero", "Lil Nas X", 9, 138};
    songDatabase[10] = (Song){10, "Watermelon Sugar", "Harry Styles", 7, 175};
    songDatabase[11] = (Song){11, "Deja Vu", "Olivia Rodrigo", 8, 215};
    songDatabase[12] = (Song){12, "Drivers License", "Olivia Rodrigo", 9, 242};
    songDatabase[13] = (Song){13, "Positions", "Ariana Grande", 7, 170};
    songDatabase[14] = (Song){14, "As It Was", "Harry Styles", 8, 167};
}

void displayAllSongs() {
    printf("\n=== Available Songs ===\n");
    for(int i = 0; i < totalSongs; i++) {
        printf("%d. %s - %s\n", i, songDatabase[i].name, songDatabase[i].artist);
    }
}

Song* getSongById(int id) {
    if(id >= 0 && id < totalSongs)
        return &songDatabase[id];
    return NULL;
}