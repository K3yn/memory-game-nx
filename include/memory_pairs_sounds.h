#ifndef MEMORY_PAIRS_SOUNDS_H
#define MEMORY_PAIRS_SOUNDS_H

enum {
	SOUND_GAME_START,
	SOUND_NAVIGATE,
    SOUND_CARD_FLIP,
    SOUND_MATCH,
    SOUND_MISMATCH,
    SOUND_LEVEL_UP,
    SOUND_VICTORY,
	SOUND_GAME_OVER,
	SOUND_COUNT
};

void load_sounds(void);
void play_sound(int sound_id);
void free_sounds(void);

#endif