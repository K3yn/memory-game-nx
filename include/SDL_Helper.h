#ifndef SDL_HELPER_H
#define SDL_HELPER_H
#include <switch.h>

extern SDL_Window * 	window;
extern SDL_Renderer * 	renderer;
extern SDL_Surface *	surface; 
extern SDL_Texture *	texture;

/*
typedef struct 
{
	SDL_Texture * texture;
	SDL_Rect SrcR;
	SDL_Rect DestR;
} 
images;
images extern icon, iconframe, timebar[2],
 cards00[16],  revcard[3],
 numero, numerosColoresTxt;*/
 
 typedef struct 
{
    SDL_Texture *texture;
    SDL_Rect SrcR;
    SDL_Rect DestR;
} images;

extern images icon;
extern images iconframe;
extern images timebar[2];
extern images cards00[16];
extern images revcard[3];
extern int numero;            // Cambiado a tipo int
extern int numerosColoresTxt; // Cambiado a tipo int
 
static inline SDL_Color SDL_MakeColour(Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
	SDL_Color colour = {r, g, b, a};
	return colour;
}


#define WHITE				SDL_MakeColour(255, 255, 255, 255)
#define RED					SDL_MakeColour(255, 0, 0, 255)
#define GREEN				SDL_MakeColour(0, 255, 0, 255)
#define BLUE				SDL_MakeColour(0, 0, 255, 255)
#define RED_DARK			SDL_MakeColour(102, 0, 0, 255)
#define GRAY				SDL_MakeColour(192, 192, 192, 255)
#define GRAY_LIGHT			SDL_MakeColour(222, 222, 222, 255)
#define BLACK_BG			SDL_MakeColour(48, 48, 48, 255)
#define BLACK				SDL_MakeColour(0, 0, 0, 255)


void SDL_ClearScreen(SDL_Renderer *renderer, SDL_Color colour);
void SDL_DrawImageScale(SDL_Texture *texture, int x, int y, int w, int h);
void SDL_DrawRect(SDL_Renderer *renderer, int x, int y, int w, int h, SDL_Color colour);
void renderTexture(SDL_Texture *tex, SDL_Renderer *ren, int Srcx, int Srcy, int Destx, int Desty, int w, int h);
//void SDL_LoadImage(SDL_Texture** texture, u8* buff, size_t size);
//void SDL_DrawCircle(SDL_Renderer *renderer, int x, int y, int r, SDL_Color colour);
//void SDL_DrawText(SDL_Renderer *renderer, TTF_Font *font, int x, int y, SDL_Color colour, const char *text);
#endif