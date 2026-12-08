#ifndef memory_pairs_savegame_H
#define memory_pairs_savegame_H

#define SAVEPATH "sdmc:/switch/Simon-NX/"
#define SAVEFILE "simon_save.dat"



extern struct stat s;
extern int err;
extern const char* savepath;
extern char filename[37]; // strlen(SAVEPATH) + strlen(SAVEFILE) + 1
extern char linea[100];// 
extern char namePlayer[3][12];
extern u16 highscore[3];
extern void generaSaveGame();
extern int leeSaveGame();
extern void saveNewHighscore();
#endif