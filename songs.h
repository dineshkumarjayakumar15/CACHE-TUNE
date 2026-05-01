#ifndef SONGS_H
#define SONGS_H

#define MAX_SONGS 15

typedef struct {
    int id;
    char name[50];
    char artist[50];
    int size;
    int playTime;
} Song;

extern Song songDatabase[MAX_SONGS];
extern int totalSongs;

void initSongDatabase();
void displayAllSongs();
Song* getSongById(int id);

#endif