#include <switch.h>
#include "memory_pairs_touch.h"
#include "memory_pairs_helper.h"

touchPosition Stylus;

bool inBox(touchPosition touch, int x1, int y1, int x2, int y2)
{
	int tx=touch.x;
	int ty=touch.y;

	if (tx > x1 && tx < x2 && ty > y1 && ty < y2)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void setCoordTouch(int numCards, int filas, int columnas ,int posiniXcards, int posiniYcards, int distIntXcards, int distIntYcards, int dimCardX, int dimCardY){
	n=0;
	for(y=0;y<filas;y++){	
		for(x=0;x<columnas;x++){
			coordTouch[n][0]=posiniXcards+(dimCardX+distIntXcards)*x;
			coordTouch[n][1]=posiniYcards+(dimCardY+distIntYcards)*y;
			coordTouch[n][2]=posiniXcards+dimCardX+(dimCardX+distIntXcards)*x;
			coordTouch[n][3]=posiniYcards+dimCardY+(dimCardY+distIntYcards)*y;// CARTA X
			n++;

		}
	}
}

void captureTouchedCard(int coordTouch[],int n)
{	
	if (inBox(Stylus, coordTouch[0], coordTouch[1], coordTouch[2], coordTouch[3]) && isTouchableCard[n]==1)//
	{

			reverseCard[n]=0;// cuando toca le damos la vuelta a las cartas
			isTouchableCard[n]=0;// anulamos para que no pueda volver a tocar
			touchedCard[contDuoTouch]=n;
			contDuoTouch++;
			contadorToquesPantalla++;

			
			/*
			char buffer[20]; // Asegúrate de que el tamaño sea lo suficientemente grande para el número
			sprintf(buffer, "tx: %d",coordTouch[0] ); // Convierte el entero a una cadena
			strcpy(entradaDbg, buffer); // Ahora puedes copiar la cadena resultante	
			
			char buffer2[20]; // Asegúrate de que el tamaño sea lo suficientemente grande para el número
			sprintf(buffer2, "tx: %d",coordTouch[1] ); // Convierte el entero a una cadena
			strcpy(entradaDbg, buffer2); // Ahora puedes copiar la cadena resultante	
			
			char buffer3[20]; // Asegúrate de que el tamaño sea lo suficientemente grande para el número
			sprintf(buffer3, "tx: %d",contadorToquesPantalla); // Convierte el entero a una cadena
			strcpy(entradaDbg, buffer3); // Ahora puedes copiar la cadena resultante	*/
	} 
}	


void touchedCardToNumber(int coordTouch[], int posX,int posY){

	/*Stylus.x= posX;
	Stylus.y= posY;
	int cartaTocada;
	int selector;
	
			if (inBox(Stylus, coordTouch[0[x], coordTouch[1][x], coordTouch[2], coordTouch[3]) && isTouchableCard[n]==1)//
			{

			}
			else{
				selector++;
			}
			cartaTocada=Selector;
			reverseCard[cartaTocada]=0;// cuando toca le damos la vuelta a las cartas
			isTouchableCard[cartaTocada]=0;// anulamos para que no pueda volver a tocar
			touchedCard[contDuoTouch]=cartaTocada;
			contDuoTouch++;	
				
		}
		
		
		
		
	*/	
}