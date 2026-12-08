#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include "SDL_Helper.h"
#include "memory_pairs_images.h"

// Variables globales o externas definidas en tu proyecto
extern SDL_Renderer *renderer;
extern SDL_Surface *surface;

void load_textures(void){
    // Time bar
    surface = IMG_Load("romfs:/resources/images/timebar-empty.png");
    timebar[0].texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);   

    surface = IMG_Load("romfs:/resources/images/timebar.png");
    timebar[1].texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    // Revcard
    surface = IMG_Load("romfs:/resources/images/cards/revcard/revcard00.png");
    revcard[0].texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);   

    // CARDS ON 
    char path[64];
    for (int i = 0; i < 16; i++) {
        snprintf(path, sizeof(path), "romfs:/resources/images/cards/set_01/card%02d.png", i);
        surface = IMG_Load(path);
        if (surface) {
            cards00[i].texture = SDL_CreateTextureFromSurface(renderer, surface);
            SDL_FreeSurface(surface);
        }
    }
}

void free_textures(void) {
    if (timebar[0].texture) {
        SDL_DestroyTexture(timebar[0].texture);
        timebar[0].texture = NULL;
    }
    if (timebar[1].texture) {
        SDL_DestroyTexture(timebar[1].texture);
        timebar[1].texture = NULL;
    }
    if (revcard[0].texture) {
        SDL_DestroyTexture(revcard[0].texture);
        revcard[0].texture = NULL;
    }
    for (int i = 0; i < 16; i++) {
        if (cards00[i].texture) {
            SDL_DestroyTexture(cards00[i].texture);
            cards00[i].texture = NULL;
        }
    }
}