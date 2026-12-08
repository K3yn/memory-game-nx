#ifndef memory_pairs_acc_H
#define memory_pairs_acc_H
extern char errorAccount[100];
extern char username[0x21];//current account playing
extern bool userAnonymous;
extern char dbgRC[2];
extern int getUserInfo(int argc, char **argv);
#endif