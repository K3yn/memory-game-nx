//#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
//#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include "SDL_helper.h"
#include "memory_pairs_touch.h"
#include <time.h>
#include "memory_pairs_helper.h"

u32 kDown = false;
u32 kHeld = false;
u32 kUp = false;;
u32 KEY_L = false;

int reverseCard[32] = {0};
int arrayCards[32] = {0};// array original
int arrayCardsRandom[32] = {0}; // array original desordenado
int n,x,y, contadorToquesPantalla = 0;

int contDuoTouch = 0;// Se utiliza para contar las 2 selecciones del usuario al buscar una pareja
int isTouchableCard[32] = {0};// array Utilizado para saber si se puede tocar una carta
int coordTouch[32][4]= { {0} };
int x,y,n = 0;
int touchedCard[2] = {0};
int numCards[3] = {0};
int filas = 0;
int columnas = 0;
int contMenuMain = 0;
int contAttempts = 0;
int chrono = 0;
int chronoDesc = 0;
int level = 0;
int posiniXcards = 0; // Posicion desde donde empezaran a desplegarse las cartas
int posiniYcards = 0; // Posicion desde donde empezaran a desplegarse las cartas
int distIntXcards = 0; // Distancia entre las cartas
int distIntYcards = 0;
int dimCardX = 0;
int dimCardY = 0;
int posX = 0;
int posY =0;

bool semContDuoTouch = false;
bool salir = false;
bool mode_main_menu = true;
bool mode_game = false;
bool mode_game_ingame = false;
bool semNextLevel = false; // Contr

char entradaDbg[10];

void loadIniVars(){
	mode_main_menu=true;
	mode_game=false;
	contMenuMain=0;
}

void resetLevelVars(){
	contDuoTouch=0;
	contAttempts=0;
	chrono=0;
	makeArrayCards(numCards[0]);
	makeArrayReverseCard(numCards[0]);
	randomArray(numCards[0]);
	setCoordTouch(numCards[0],filas, columnas, posiniXcards, posiniYcards, distIntXcards, distIntYcards, dimCardX, dimCardY);
	semNextLevel=false;	
}

void makeArrayCards(int numCards){
	int z=0;int n=0;
	for(n=0;n<numCards;n++){// Llenamos el array del mazo {0,0,1,1,2,2,3,3,........}
		if(n%2==0){
			arrayCards[n]=z;
			arrayCards[n+1]=z;
			z++;
		}
	}
}

void makeArrayReverseCard(int numCards){
	for(n=0;n<numCards; n++){
		reverseCard[n]=1;// ponemos todas las cartas cubiertas
		isTouchableCard[n]=1;// Ponemos todas las cartas tocables
	}
}
void randomArray(int numCards){

	int estalibre[numCards];
	int i,pos;
	time_t t;

	//semilla para el rand
	srand((unsigned) time(&t));

	//inicializacion de los arrays
	for(i=0;i<numCards;i++){
		estalibre[i]=1;//1 -> libre, 0 -> ocupado
	}

	for(i=0;i<numCards;i++)	{
		pos=rand()%numCards;
		//este bucle evita que dos elementos sean guardados en la misma posicion
		while (estalibre[pos]==0)pos=rand()%numCards;
		arrayCardsRandom[pos]=arrayCards[i];
		estalibre[pos]=0;
	}
}
void displayCards(int numCards, int filas, int columnas, int posiniXcards, int posiniYcards, int distIntXcards, int distIntYcards, int dimCardX, int dimCardY){

	n=0;
	for(y=0;y<filas;y++){
		for(x=0;x<columnas;x++){
			SDL_DrawImageScale(cards00[arrayCardsRandom[n]].texture, posiniXcards+(dimCardX+distIntXcards)*x, posiniYcards+(distIntYcards+dimCardY)*y, dimCardX, dimCardY);
			n++;
		}
	}
}
void displayReverseCards(int numCards, int filas, int columnas, int posiniXcards, int posiniYcards, int distIntXcards, int distIntYcards, int dimCardX, int dimCardY){
	n=0;
	for(y=0;y<filas;y++){
		for(x=0;x<columnas; x++){
			if(reverseCard[n]==1)
			{
				SDL_DrawImageScale(revcard[0].texture, posiniXcards+(dimCardX+distIntXcards)*x, posiniYcards+(distIntYcards+dimCardY)*y, dimCardX,dimCardY);
			}
			n++;
		}
	}
}

