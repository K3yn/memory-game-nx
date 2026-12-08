#ifndef memory_pairs_touch_H
#define memory_pairs_touch_H


// Suponiendo que touchPosition está definido como:

typedef struct {
    int x;  // Coordenada X
    int y;  // Coordenada Y
} touchPosition;

extern touchPosition Stylus;

bool inBox(touchPosition touch, int x1, int y1, int x2, int y2);

void setCoordTouch(int numCards, int filas, int columnas, int posiniXcards, int posiniYcards, int distIntXcards, int distIntYcards, int dimCardX, int dimCardY);
void captureTouchedCard(int coordTouch[],int n);// Detectamos que carta esta tocando
void touchedCardToNumber(int coordTouch[], int posX, int posY);
#endif