// typedef enum SfxId { SFX_GAMEMUSIC, SFX_MENUMUSIC, SFX_EXPLOSION, SFX_GAMEOVER, SFX_SHOT, SFX_COUNT } SfxId;
#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H


#include "raylib/raylib.h"
#include <stdbool.h>

#define VOICES 4

typedef enum SfxId
{
    SFX_EXPLOSION,
    SFX_GAMEOVER,
    SFX_SHOT,
    SFX_COUNT
} SfxId;
typedef enum MusicId
{
    MUSIC_GAME,
    MUSIC_MENU,
    MUSIC_COUNT
} MusicId;

typedef struct SfxBank
{
    Sound source;
    Sound voices[VOICES]; 
    int next;
} SfxBank;

typedef struct AudioState
{
    SfxBank banks[SFX_COUNT];
    Music tracks[MUSIC_COUNT];
    int current; // MusicId, or -1 when nothing plays
    bool ready;
} AudioState;

static AudioState g_audio;

static const char *SFX_FILES[SFX_COUNT] = {
    "./resources/sounds/sfx/Explosion.mp3",
    "./resources/sounds/sfx/GameOver.mp3",
    "./resources/sounds/sfx/Shot.mp3",
};

static const char *MUSIC_FILES[MUSIC_COUNT] = {
    "./resources/sounds/music/GameMusic.mp3",
    "./resources/sounds/music/MenuMusic.mp3",
};

void InitAudio(void);    
void ShutdownAudio(void); 
void UpdateAudio(void);   
void PlaySfx(SfxId id);
void PlayMusic(MusicId id); 
void StopMusic(void);

#endif

// #ifndef AUDIO_H
// #define AUDIO_H

// typedef struct SfxBank
// {
//     Sound  source;
//     Sound *voices;
//     int    next;
// } SfxBank;

// struct Audio
// {
//     SfxBank banks[SFX_COUNT];
//     Music   tracks[MUSIC_COUNT];
//     int     current;             
// };

// typedef enum SfxId { SFX_EXPLOSION, SFX_GAMEOVER, SFX_SHOT, SFX_COUNT } SfxId;
// typedef enum MusicId { MUSIC_GAME, MUSIC_MENU, MUSIC_COUNT } MusicId;

// typedef struct Audio Audio;

// Audio *AudioCreate(void);
// void   AudioDestroy(Audio *a);
// void   AudioUpdate(Audio *a);
// void   AudioPlaySfx(Audio *a, SfxId id);
// void   AudioPlayMusic(Audio *a, MusicId id);
// void   AudioStopMusic(Audio *a);

// #endif
#pragma endregion