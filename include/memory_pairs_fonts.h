#ifndef MEMORY_PAIRS_FONTS_H
#define MEMORY_PAIRS_FONTS_H

#include <stdbool.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

// Inicializa la caché dinámica de fuentes Regular y Bold.
bool initMemoryPairsFonts(void);

// Libera todas las fuentes almacenadas en caché.
void cleanupMemoryPairsFonts(void);

// Texto Regular.
void drawMemoryPairsTextRegular(
    SDL_Renderer *renderer,
    const char *text,
    int x,
    int y,
    int size,
    SDL_Color color
);

// Texto Bold.
void drawMemoryPairsTextBold(
    SDL_Renderer *renderer,
    const char *text,
    int x,
    int y,
    int size,
    SDL_Color color
);

// Texto Regular centrado horizontalmente.
void drawMemoryPairsTextRegularCentered(
    SDL_Renderer *renderer,
    const char *text,
    int y,
    int size,
    SDL_Color color
);

// Texto Bold centrado horizontalmente.
void drawMemoryPairsTextBoldCentered(
    SDL_Renderer *renderer,
    const char *text,
    int y,
    int size,
    SDL_Color color
);

// Texto Regular alineado a la derecha respecto a rightX.
void drawMemoryPairsTextRegularRightAligned(
    SDL_Renderer *renderer,
    const char *text,
    int rightX,
    int y,
    int size,
    SDL_Color color
);

// Texto Bold alineado a la derecha respecto a rightX.
void drawMemoryPairsTextBoldRightAligned(
    SDL_Renderer *renderer,
    const char *text,
    int rightX,
    int y,
    int size,
    SDL_Color color
);

#endif
