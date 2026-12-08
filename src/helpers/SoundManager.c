#include "helpers/SoundManager.h"
#include "raylib/raylib.h"
#include <stdbool.h>

#define VOICES 4

typedef struct SfxBank
{
    Sound source;
    Sound voices[VOICES];      // aliases of source, so the same effect can overlap
    int   next;
} SfxBank;

typedef struct AudioState
{
    SfxBank banks[SFX_COUNT];
    Music   tracks[MUSIC_COUNT];
    int     current;           // MusicId, or -1 when nothing plays
    bool    ready;
} AudioState;

static AudioState g_audio;     // the only instance, invisible outside this file

static const char *SFX_FILES[SFX_COUNT] = {
    "./resources/sounds/sfx/Explosion.mp3",
    "./resources/sounds/sfx/GameOver.mp3",
    "./resources/sounds/sfx/Shot.mp3",
};

static const char *MUSIC_FILES[MUSIC_COUNT] = {
    "./resources/sounds/music/GameMusic.mp3",
    "./resources/sounds/music/MenuMusic.mp3",
};

void InitAudio(void)
{
    if (g_audio.ready) return;               // protects against a double init

    InitAudioDevice();
    g_audio.current = -1;

    for (int i = 0; i < SFX_COUNT; i++)
    {
        SfxBank *b = &g_audio.banks[i];
        b->source = LoadSound(SFX_FILES[i]);
        for (int v = 0; v < VOICES; v++)
            b->voices[v] = LoadSoundAlias(b->source);
    }

    for (int i = 0; i < MUSIC_COUNT; i++)
    {
        g_audio.tracks[i] = LoadMusicStream(MUSIC_FILES[i]);
        g_audio.tracks[i].looping = true;
        SetMusicVolume(g_audio.tracks[i], 0.4f);
    }

    g_audio.ready = true;
}

void UpdateAudio(void)
{
    if (!g_audio.ready || g_audio.current < 0) return;
    UpdateMusicStream(g_audio.tracks[g_audio.current]);   // only the playing track
}

void PlaySfx(SfxId id)
{
    if (!g_audio.ready) return;

    SfxBank *b = &g_audio.banks[id];
    PlaySound(b->voices[b->next]);
    b->next = (b->next + 1) % VOICES;
}

void PlayMusic(MusicId id)
{
    if (!g_audio.ready || g_audio.current == (int)id) return;

    if (g_audio.current >= 0) StopMusicStream(g_audio.tracks[g_audio.current]);
    g_audio.current = id;
    PlayMusicStream(g_audio.tracks[id]);
}

void StopMusic(void)
{
    if (!g_audio.ready) return;

    if (g_audio.current >= 0) StopMusicStream(g_audio.tracks[g_audio.current]);
    g_audio.current = -1;
}

void ShutdownAudio(void)
{
    if (!g_audio.ready) return;

    for (int i = 0; i < MUSIC_COUNT; i++)
        UnloadMusicStream(g_audio.tracks[i]);

    for (int i = 0; i < SFX_COUNT; i++)
    {
        SfxBank *b = &g_audio.banks[i];
        for (int v = 0; v < VOICES; v++) UnloadSoundAlias(b->voices[v]);   // aliases first
        UnloadSound(b->source);
    }

    CloseAudioDevice();
    g_audio = (AudioState){0};               // back to the "not ready" state
}
#pragma region pointer version
// #include "helpers/SoundManager.h"          // adjust the path
// #include "raylib/raylib.h"
// #include <stdlib.h>

// #define VOICES 4


// static const char *SFX_FILES[SFX_COUNT] = {

//     "./resources/sounds/sfx/Explosion.mp3",
//     "./resources/sounds/sfx/GameOver.mp3",
//     "./resources/sounds/sfx/Shot.mp3"
// };

// static const char *MUSIC_FILES[MUSIC_COUNT] = {
//     "./resources/sounds/music/GameMusic.mp3",
//     "./resources/sounds/music/MenuMusic.mp3",
// };

// Audio *AudioCreate(void)
// {
//     Audio *a = calloc(1, sizeof *a);          // zeroed, so unloading a half-built Audio is safe
//     if (!a) { TraceLog(LOG_ERROR, "audio alloc failed"); return NULL; }

//     InitAudioDevice();
//     a->current = -1;

//     for (int i = 0; i < SFX_COUNT; i++)
//     {
//         SfxBank *b = &a->banks[i];
//         b->source = LoadSound(SFX_FILES[i]);
//         b->voices = calloc(VOICES, sizeof *b->voices);
//         if (!b->voices) { AudioDestroy(a); return NULL; }

//         for (int v = 0; v < VOICES; v++)
//             b->voices[v] = LoadSoundAlias(b->source);
//     }

//     for (int i = 0; i < MUSIC_COUNT; i++)
//     {
//         a->tracks[i] = LoadMusicStream(MUSIC_FILES[i]);
//         a->tracks[i].looping = true;          // set on the stored copy
//         SetMusicVolume(a->tracks[i], 0.4f);
//     }
//     return a;
// }

// void AudioUpdate(Audio *a)
// {
//     if (a->current >= 0)
//         UpdateMusicStream(a->tracks[a->current]);   // only the playing track
// }

// void AudioPlaySfx(Audio *a, SfxId id)
// {
//     SfxBank *b = &a->banks[id];
//     Sound s = b->voices[b->next];
//     b->next = (b->next + 1) % VOICES;
//     PlaySound(s);
// }

// void AudioPlayMusic(Audio *a, MusicId id)
// {
//     if (a->current == (int)id) return;
//     if (a->current >= 0) StopMusicStream(a->tracks[a->current]);

//     a->current = id;
//     PlayMusicStream(a->tracks[id]);
// }

// void AudioStopMusic(Audio *a)
// {
//     if (a->current >= 0) StopMusicStream(a->tracks[a->current]);
//     a->current = -1;
// }

// void AudioDestroy(Audio *a)
// {
//     if (!a) return;

//     for (int i = 0; i < MUSIC_COUNT; i++)
//         UnloadMusicStream(a->tracks[i]);

//     for (int i = 0; i < SFX_COUNT; i++)
//     {
//         SfxBank *b = &a->banks[i];
//         if (b->voices)
//             for (int v = 0; v < VOICES; v++) UnloadSoundAlias(b->voices[v]);   // aliases first
//         free(b->voices);
//         UnloadSound(b->source);
//     }

//     CloseAudioDevice();
//     free(a);
// }
#pragma endregion