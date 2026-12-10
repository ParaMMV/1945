#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

#include "raylib/raylib.h"
#include <stdbool.h>

#define VOICES 4 // copies of each sound, lets one sfx overlap itself

/// @brief ids of the sound effects
typedef enum SfxId
{
    SFX_EXPLOSION, // explosion
    SFX_GAMEOVER,  // game over
    SFX_SHOT,      // shot
    SFX_COUNT      // number of sfx, keep last
} SfxId;

/// @brief ids of the music tracks
typedef enum MusicId
{
    MUSIC_GAME, // in-game music
    MUSIC_MENU, // menu music
    MUSIC_COUNT // number of tracks, keep last
} MusicId;

/// @brief a sound effect with several voices so it can overlap itself
typedef struct SfxBank
{
    Sound source;         // original sound
    Sound voices[VOICES]; // aliases of the source, played in turn
    int next;             // index of the next voice to play
} SfxBank;

/// @brief all the audio data
typedef struct AudioState
{
    SfxBank banks[SFX_COUNT];  // sound effects
    Music tracks[MUSIC_COUNT]; // music tracks
    int current;               // MusicId playing, or -1 when nothing plays
    bool ready;                // true once the audio is initialized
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

/// @brief opens the audio device and loads all sounds and music
void InitAudio(void);

/// @brief unloads all sounds and music and closes the audio device
void ShutdownAudio(void);

/// @brief updates the music stream, call every frame
void UpdateAudio(void);

/// @brief plays a sound effect
/// @param id sound effect to play
void PlaySfx(SfxId id);

/// @brief plays a music track, replacing the current one
/// @param id track to play
void PlayMusic(MusicId id);

/// @brief stops the current music
void StopMusic(void);

#endif