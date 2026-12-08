//typedef enum SfxId { SFX_GAMEMUSIC, SFX_MENUMUSIC, SFX_EXPLOSION, SFX_GAMEOVER, SFX_SHOT, SFX_COUNT } SfxId;

#ifndef SOUND_MANAGER_H
#define SOUND_MANAGER_H

typedef enum SfxId   { SFX_EXPLOSION, SFX_GAMEOVER, SFX_SHOT, SFX_COUNT } SfxId;
typedef enum MusicId { MUSIC_GAME, MUSIC_MENU, MUSIC_COUNT } MusicId;

void InitAudio(void);          // once, after InitWindow
void ShutdownAudio(void);      // once, before CloseWindow
void UpdateAudio(void);        // once per frame, in every game state
void PlaySfx(SfxId id);
void PlayMusic(MusicId id);    // does nothing if that track is already playing
void StopMusic(void);

#endif





#pragma region pointerVersion
// #ifndef AUDIO_H
// #define AUDIO_H

// typedef struct SfxBank
// {
//     Sound  source;
//     Sound *voices;                  // heap array of aliases
//     int    next;
// } SfxBank;

// struct Audio
// {
//     SfxBank banks[SFX_COUNT];
//     Music   tracks[MUSIC_COUNT];
//     int     current;                // MusicId, or -1 when nothing plays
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