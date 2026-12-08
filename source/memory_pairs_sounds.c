#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

#include "memory_pairs_sounds.h"

static Mix_Chunk *sounds[SOUND_COUNT] = { NULL };

void load_sounds(void)
{
    // Inicializar el sistema de audio.
    if (Mix_OpenAudio(48000, AUDIO_S16SYS, 2, 1024) < 0)
    {
        printf("Error al inicializar SDL_mixer: %s\n", Mix_GetError());
        return;
    }

    Mix_AllocateChannels(8);
	// Sonido al comenzar una partida.
	sounds[SOUND_GAME_START] =
		Mix_LoadWAV("romfs:/resources/sounds/game/win-jingle.wav");
	// Sonido al comenzar una partida.
	sounds[SOUND_NAVIGATE] =
		Mix_LoadWAV("romfs:/resources/sounds/game/menu_navigate.wav");		
    // Sonido al descubrir una carta.
    sounds[SOUND_CARD_FLIP] =
        Mix_LoadWAV("romfs:/resources/sounds/cards/card-flip-1.wav");

    // Sonido al encontrar una pareja.
    sounds[SOUND_MATCH] =
        Mix_LoadWAV("romfs:/resources/sounds/game/correct-answer-ding.wav");

    // Sonido al fallar una pareja.
    sounds[SOUND_MISMATCH] =
        Mix_LoadWAV("romfs:/resources/sounds/cards/card-invalid-drop.wav");

    // Sonido al pasar de nivel.
    sounds[SOUND_LEVEL_UP] =
        Mix_LoadWAV("romfs:/resources/sounds/game/level-up-bells.wav");

    // Sonido de victoria.
    sounds[SOUND_VICTORY] =
        Mix_LoadWAV("romfs:/resources/sounds/game/victory-fanfare.wav");
    // Sonido de game over.
    sounds[SOUND_GAME_OVER] =
        Mix_LoadWAV("romfs:/resources/sounds/game/game_over.wav");
		
    // Comprobar la carga de los sonidos.
    for (int i = 0; i < SOUND_COUNT; i++)
    {
        if (sounds[i] == NULL)
        {
            printf("Error cargando sonido %d: %s\n",
                   i, Mix_GetError());
        }
    }
}

void play_sound(int sound_id)
{
    if (sound_id < 0 || sound_id >= SOUND_COUNT)
        return;

    if (sounds[sound_id] != NULL)
    {
        Mix_PlayChannel(-1, sounds[sound_id], 0);
    }
}

void free_sounds(void)
{
    for (int i = 0; i < SOUND_COUNT; i++)
    {
        if (sounds[i] != NULL)
        {
            Mix_FreeChunk(sounds[i]);
            sounds[i] = NULL;
        }
    }

    Mix_CloseAudio();
}