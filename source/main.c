
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/types.h>
#include <switch.h>
#include <errno.h>
#include <time.h>
#include <sys/stat.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

#include "SDL_Helper.h"
#include "memory_pairs_helper.h"
#include "memory_pairs_touch.h"
#include "memory_pairs_fonts.h"
#include "memory_pairs_images.h"
#include "memory_pairs_acc.h"
#include "memory_pairs_savegame.h"
#include "memory_pairs_sounds.h"

// Macros de compatibilidad
#define KEY_PLUS HidNpadButton_Plus
#define KEY_L HidNpadButton_L
#define KEY_TOUCH (1U << 30)

char resultado[10];
char charContDuoTouch[20];
char charTouchCoard0[2];
char charTouchCoard1[2];
char charArrayCard0[2];
char charArrayCard1[2];
char charFin[10];
char charLevel[10];
char charContAttempts[10];
char charCronometro[10];
char charTimeNow[10];
char charTimeAnt[10];
char charCronoDesc[10];

int timeAnt;
int timeNow;
int timeLimitLevel;

bool mode_game_over;
bool mode_game_next_level;
bool ignoreTouchUntilRelease = false;

SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
SDL_Surface *surface = NULL;
SDL_Texture *texture = NULL;

void displayGame()
{
    SDL_ClearScreen(renderer, WHITE);

    // SDL_DrawRect(renderer,0,0,1280,768,WHITE);
    drawMemoryPairsTextRegular(renderer, "MEMORY GAME -", 60, 15, 60, GRAY);
    drawMemoryPairsTextRegular(renderer, "NX", 540, 15, 60, RED);

    if (mode_main_menu)
    {
        drawMemoryPairsTextRegular(renderer, "PLAY", 500, 200, 80, GRAY);
        drawMemoryPairsTextRegular(renderer, "EXIT", 500, 400, 80, GRAY);

        switch (contMenuMain)
        {
            case 0:
                drawMemoryPairsTextRegular(renderer, "PLAY", 500, 200, 80, GREEN);
                break;

            case 1:
                drawMemoryPairsTextRegular(renderer, "EXIT", 500, 400, 80, GREEN);
                break;

            default:
                break;
        }
    }
    else if (mode_game)
    {
        drawMemoryPairsTextRegular(renderer, "LEVEL", 1100, 10, 20, BLUE);
        drawMemoryPairsTextRegular(renderer, charLevel, 1200, 10, 20, BLACK);
        drawMemoryPairsTextRegular(renderer, "SCORE", 1100, 30, 20, BLUE);
        drawMemoryPairsTextRegular(renderer, charLevel, 1200, 30, 20, BLACK);
        drawMemoryPairsTextRegular(renderer, charContAttempts, 800, 65, 20, BLACK);
        drawMemoryPairsTextRegular(renderer, charCronoDesc, 850, 65, 20, BLACK);
        drawMemoryPairsTextRegular(renderer, charCronometro, 40, 690, 20, BLACK);
        drawMemoryPairsTextRegular(renderer, charTimeNow, 120, 690, 20, BLACK);
        drawMemoryPairsTextRegular(renderer, charTimeAnt, 220, 690, 20, BLACK);

        renderTexture(timebar[1].texture, renderer, 0, 0, 700, 40, 290, 20);
        renderTexture(timebar[0].texture, renderer,
                      145 - (145 / timeLimitLevel) * chrono,
                      0,
                      990 - (290 / timeLimitLevel) * chrono,
                      40,
                      (290 / timeLimitLevel) * chrono,
                      20);

        if (mode_game_ingame)
        {
            displayCards(numCards[0], filas, columnas,
                         posiniXcards, posiniYcards,
                         distIntXcards, distIntYcards,
                         dimCardX, dimCardY);

            displayReverseCards(numCards[0], filas, columnas,
                                posiniXcards, posiniYcards,
                                distIntXcards, distIntYcards,
                                dimCardX, dimCardY);
        }
        else if (mode_game_next_level)
        {
            SDL_DrawRect(renderer, 320, 180, 640, 400, GRAY_LIGHT);
            drawMemoryPairsTextRegular(renderer, "NEXT", 480, 200, 60, BLACK);
            drawMemoryPairsTextRegular(renderer, "LEVEL", 660, 200, 60, RED);
        }
        else if (mode_game_over)
        {
            renderTexture(timebar[1].texture, renderer, 0, 0, 700, 40, 290, 20);
            renderTexture(timebar[0].texture, renderer,
                          145 - (145 / timeLimitLevel) * chrono,
                          0,
                          990 - (290 / timeLimitLevel) * chrono,
                          40,
                          (290 / timeLimitLevel) * chrono,
                          20);

            drawMemoryPairsTextRegular(renderer, "GAME", 500, 280, 60, GRAY);
            drawMemoryPairsTextRegular(renderer, "OVER", 700, 280, 60, RED);
        }
    }

    SDL_RenderPresent(renderer);
}

void manageControls()
{
    if (mode_main_menu)
    {
        bool confirmarAccion = false;
		int previousContMenuMain = contMenuMain;
		
        if ((kDown & HidNpadButton_Up) ||
            (kDown & HidNpadButton_StickLUp) ||
            (kDown & HidNpadButton_StickRUp))
        {
            if (contMenuMain == 0){
                contMenuMain = 1;
			}
            else
                contMenuMain = 0;
        }
        else if ((kDown & HidNpadButton_Down) ||
                 (kDown & HidNpadButton_StickLDown) ||
                 (kDown & HidNpadButton_StickRDown))
        {
            if (contMenuMain == 1)
                contMenuMain = 0;
            else
                contMenuMain = 1;
        }

        if (kDown & KEY_TOUCH)
        {
            if (inBox(Stylus, 500, 210, 700, 280))
            {
                if (contMenuMain == 0)
                    confirmarAccion = true;
                else
                    contMenuMain = 0;
            }
            else if (inBox(Stylus, 500, 410, 700, 480))
            {
                if (contMenuMain == 1)
                    confirmarAccion = true;
                else
                    contMenuMain = 1;
            }
        }
		
		// 2. Si el valor cambió, reproducimos el sonido de navegación/hover
        if (contMenuMain != previousContMenuMain)
        {
            play_sound(SOUND_NAVIGATE); // O la constante de sonido que prefieras para el menú
		}
		
        if (kDown & HidNpadButton_A)
        {
            confirmarAccion = true;
        }

        if (confirmarAccion)
        {
            if (contMenuMain == 0)
            {
				// Empieza la partida
				play_sound(SOUND_GAME_START);
				SDL_Delay(2500);
				mode_main_menu = false;
                mode_game = true;
                mode_game_ingame = true;

                level = 1;
                semNextLevel = true;
                chrono = 0;

                makeArrayReverseCard(8);
                randomArray(8);

                setCoordTouch(8, 2, 4, 120, 120, 80, 40, 190, 255);

                ignoreTouchUntilRelease = true;
            }
            else if (contMenuMain == 1)
            {
                salir = true;
            }
        }
    }
    else if (mode_game)
    {
        if (mode_game_ingame)
        {
            if (semNextLevel)
            {
                switch (level)
                {
                    case 1:
                        numCards[0] = 8;
                        filas = 2;
                        columnas = 4;
                        timeLimitLevel = 20;
                        posiniXcards = 120;
                        posiniYcards = 120;
                        distIntXcards = 80;
                        distIntYcards = 40;
                        dimCardX = 190;
                        dimCardY = 255;
                        break;

                    case 2:
                        numCards[0] = 12;
                        filas = 2;
                        columnas = 6;
                        timeLimitLevel = 35;
                        posiniXcards = 55;
                        posiniYcards = 180;
                        distIntXcards = 60;
                        distIntYcards = 40;
                        dimCardX = 142;
                        dimCardY = 190;
                        break;

                    case 3:
                        numCards[0] = 16;
                        filas = 2;
                        columnas = 8;
                        timeLimitLevel = 50;
                        posiniXcards = 55;
                        posiniYcards = 180;
                        distIntXcards = 40;
                        distIntYcards = 40;
                        dimCardX = 112;
                        dimCardY = 150;
                        break;

                    case 4:
                        numCards[0] = 24;
                        filas = 4;
                        columnas = 6;
                        timeLimitLevel = 60;
                        posiniXcards = 200;
                        posiniYcards = 95;
                        distIntXcards = 40;
                        distIntYcards = 0;
                        dimCardX = 112;
                        dimCardY = 150;
                        break;

                    case 5:
                        numCards[0] = 32;
                        filas = 4;
                        columnas = 8;
                        timeLimitLevel = 75;
                        posiniXcards = 100;
                        posiniYcards = 95;
                        distIntXcards = 25;
                        distIntYcards = 0;
                        dimCardX = 112;
                        dimCardY = 150;
                        break;

                    default:
                        break;
                }

                resetLevelVars();
                chrono = 0;
            }

            if (contDuoTouch < 2)
            {
                if (kDown & KEY_TOUCH)
                {
                    int previousContDuoTouch = contDuoTouch;

                    n = 0;

                    for (y = 0; y < filas; y++)
                    {
                        for (x = 0; x < columnas; x++)
                        {
                            captureTouchedCard(coordTouch[n], n);
                            n++;
                        }
                    }

                    // Sonido al descubrir una carta.
                    if (contDuoTouch > previousContDuoTouch)
                    {
                        play_sound(SOUND_CARD_FLIP);
                    }
                }

                itoa(touchedCard[0], charTouchCoard0, 10);
                itoa(touchedCard[1], charTouchCoard1, 10);
                itoa(contDuoTouch, charContDuoTouch, 10);
            }
            else if (contDuoTouch == 2)
            {
                if (arrayCardsRandom[touchedCard[0]] ==
                    arrayCardsRandom[touchedCard[1]])
                {
                    strcpy(resultado, "acierto");

                    // Sonido al encontrar una pareja.
                    play_sound(SOUND_MATCH);
                }
                else
                {
                    strcpy(resultado, "fallo");

                    // Sonido al fallar una pareja.
                    play_sound(SOUND_MISMATCH);

                    SDL_Delay(1000);

                    reverseCard[touchedCard[0]] = 1;
                    reverseCard[touchedCard[1]] = 1;

                    isTouchableCard[touchedCard[0]] = 1;
                    isTouchableCard[touchedCard[1]] = 1;

                    touchedCard[0] = -1;
                    touchedCard[1] = -1;

                    kDown &= ~KEY_TOUCH;
                }

                contDuoTouch++;
                contAttempts++;
            }
            else if (contDuoTouch == 3)
            {
                for (x = 0; x < numCards[0]; x++)
                {
                    if (isTouchableCard[x] != 0)
                    {
                        x = 100;
                        contDuoTouch = 0;
                    }
                }

                if (x == numCards[0])
                {
                    strcpy(charFin, "Se acabo");
                    contDuoTouch++;
                }
            }
            else if (contDuoTouch == 4)
            {
                // Sonido al completar el nivel.
                if (level >= 5)
                {
                    play_sound(SOUND_VICTORY);
                }
                else
                {
                    play_sound(SOUND_LEVEL_UP);
                }

                SDL_Delay(2000);

                semNextLevel = true;
                mode_game_ingame = false;
                mode_game_next_level = true;
            }

            if (kUp & KEY_L)
            {
                SDL_Delay(750);
                loadIniVars();
                resetLevelVars();
                chrono = 0;
            }

            timeNow = SDL_GetTicks();

            if (timeNow - timeAnt > 1000)
            {
                chrono++;

                if (chrono >= 1000)
                    chrono = 1000;

                timeAnt = timeNow;
            }

            chronoDesc = timeLimitLevel - chrono;

            if (chronoDesc < 0)
            {
                chronoDesc = 0;
            }

            if (chronoDesc == 0)
            {   // Game Over
				play_sound(SOUND_GAME_OVER);
                mode_game_ingame = false;
                mode_game_over = true;
            }

            itoa(timeAnt, charTimeAnt, 10);
            itoa(timeNow, charTimeNow, 10);
            itoa(chrono, charCronometro, 10);
            itoa(level, charLevel, 10);
            itoa(contDuoTouch, charContDuoTouch, 10);
            itoa(arrayCardsRandom[touchedCard[0]], charArrayCard0, 10);
            itoa(arrayCardsRandom[touchedCard[1]], charArrayCard1, 10);
            itoa(contAttempts, charContAttempts, 10);
            itoa(chronoDesc, charCronoDesc, 10);
        }
        else if (mode_game_next_level)
        {
            level++;

            SDL_Delay(3000);

            mode_game_next_level = false;
            mode_game_ingame = true;
            chrono = 0;

            if (level == 2)
            {
                makeArrayReverseCard(12);
                randomArray(12);
                setCoordTouch(12, 2, 6, 55, 180, 60, 40, 142, 190);
            }
            else if (level == 3)
            {
                makeArrayReverseCard(16);
                randomArray(16);
                setCoordTouch(16, 2, 8, 55, 180, 40, 40, 112, 150);
            }
            else if (level == 4)
            {
                makeArrayReverseCard(24);
                randomArray(24);
                setCoordTouch(24, 4, 6, 200, 95, 40, 0, 112, 150);
            }
            else if (level == 5)
            {
                makeArrayReverseCard(32);
                randomArray(32);
                setCoordTouch(32, 4, 8, 100, 95, 25, 0, 112, 150);
            }
        }
        else if (mode_game_over)
        {
			mode_game_over = false;
            mode_game = false;
            mode_main_menu = true;

            resetLevelVars();

            semNextLevel = true;
            level = 1;
            chrono = 0;

            SDL_Delay(3000);
        }
    }
}

int main(int argc, char **argv)
{
    socketInitializeDefault();
    nxlinkStdio();
    romfsInit();

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0)
    {
        // Error de SDL
    }

    // Inicializar y cargar los efectos de sonido.
    load_sounds();

    IMG_Init(IMG_INIT_PNG);
    TTF_Init();

    srand(time(NULL));

    window = SDL_CreateWindow(
        "Main-Window",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        0,
        0,
        SDL_WINDOW_FULLSCREEN_DESKTOP
    );

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);

    SDL_RenderSetLogicalSize(renderer, 1280, 720);

    load_textures();

    if (!initMemoryPairsFonts())
    {
        printf("Error: no se pudieron inicializar las fuentes: %s\n",
               TTF_GetError());

        salir = true;
    }

    loadIniVars();

    makeArrayReverseCard(8);
    randomArray(8);

    setCoordTouch(8, 2, 4, 120, 120, 80, 40, 190, 255);

    level = 1;
    semNextLevel = true;
    mode_main_menu = true;

    padConfigureInput(1, HidNpadStyleSet_NpadStandard);

    PadState pad;
    padInitializeDefault(&pad);

    hidInitializeTouchScreen();

    while (appletMainLoop())
    {
        padUpdate(&pad);

        kDown = (u32)padGetButtonsDown(&pad);
        kUp = (u32)padGetButtonsUp(&pad);
        kHeld = (u32)padGetButtons(&pad);

        HidTouchScreenState state = {0};
        static bool touchWasActive = false;

        if (hidGetTouchScreenStates(&state, 1) && state.count > 0)
        {
            Stylus.x = state.touches[0].x;
            Stylus.y = state.touches[0].y;

            if (ignoreTouchUntilRelease)
            {
                kDown &= ~KEY_TOUCH;
            }
            else
            {
                if (!touchWasActive)
                {
                    kDown |= KEY_TOUCH;
                    touchWasActive = true;
                }
            }
        }
        else
        {
            Stylus.x = -1;
            Stylus.y = -1;

            touchWasActive = false;
            ignoreTouchUntilRelease = false;
        }

        if (kDown & KEY_PLUS || salir)
            break;

        displayGame();
        manageControls();
    }

    // ==========================================
    // CIERRE Y LIBERACIÓN SEGURA (ORDEN LIFO)
    // ==========================================

    // 1. Liberar todas las texturas de la GPU primero.
    free_textures();
    cleanupMemoryPairsFonts();

    // 2. Destruir Renderizador y Ventana de SDL.
    if (renderer != NULL)
    {
        SDL_DestroyRenderer(renderer);
        renderer = NULL;
    }

    if (window != NULL)
    {
        SDL_DestroyWindow(window);
        window = NULL;
    }

    // 3. Cerrar extensiones y subsistemas de SDL.
    free_sounds();

    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    // 4. Cerrar servicios de la Switch.
    romfsExit();
    socketExit();

    return 0;
}
