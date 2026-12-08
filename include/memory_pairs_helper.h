#ifndef memory_pairs_helper_H
#define memory_pairs_helper_H

extern u32 kDown;
extern u32 kHeld;
extern u32 kUp;
extern u32 KEY_L;

extern int reverseCard[32];
extern int arrayCards[32];// array original
extern int arrayCardsRandom[32];// array original desordenado
extern int n,x,y, contadorToquesPantalla;

extern int contDuoTouch;// Se utiliza para contar las 2 selecciones del usuario al buscar una pareja
extern int isTouchableCard[32];// array Utilizado para saber si se puede tocar una carta
extern int coordTouch[32][4];
extern int x,y,n;
extern int reverseCard[32];
extern int touchedCard[2];
extern int arrayCardsRandom[32];
extern int numCards[3];
extern int filas;
extern int columnas;
extern int contMenuMain;
extern int contAttempts;
extern int chrono;
extern int chronoDesc;
extern int level;
extern int posiniXcards; // Posicion desde donde empezaran a desplegarse las cartas
extern int posiniYcards; // Posicion desde donde empezaran a desplegarse las cartas
extern int distIntXcards; // Distancia entre las cartas
extern int distIntYcards;
extern int dimCardX;
extern int dimCardY;
extern int posX;
extern int posY;

extern bool semContDuoTouch;
extern bool salir;
extern bool mode_main_menu;
extern bool mode_game;
extern bool mode_game_ingame;
extern bool semNextLevel; // Controlamos el cambio de nivel (bf)

extern char entradaDbg[10];

void loadIniVars();
void resetLevelVars();
void makeArrayCards(int numCards);
void makeArrayReverseCard(int numCards);
void randomArray(int numCards);// Desordenamos el array aleatoriamente
void displayCards(int numCards, int filas, int columnas, int posiniXcards, int posiniYcards, int distIntXcards, int distIntYcards, int dimCardX, int dimCardY); // presentamos las cartas
void displayReverseCards(int numCards, int filas, int columnas, int posiniXcards, int posiniYcards, int distIntXcards, int distIntYcards, int dimCardX, int dimCardY);// tapamos las cartas

#endif