#include "helpers/SoundManager.h"

void InitAudio(void)
{
    if (g_audio.ready)
        return;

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
    if (!g_audio.ready || g_audio.current < 0)
        return;
    UpdateMusicStream(g_audio.tracks[g_audio.current]);
}

void PlaySfx(SfxId id)
{
    if (!g_audio.ready)
        return;

    SfxBank *b = &g_audio.banks[id];
    PlaySound(b->voices[b->next]);
    b->next = (b->next + 1) % VOICES;
}

void PlayMusic(MusicId id)
{
    if (!g_audio.ready || g_audio.current == (int)id)
        return;

    if (g_audio.current >= 0)
        StopMusicStream(g_audio.tracks[g_audio.current]);
    g_audio.current = id;
    PlayMusicStream(g_audio.tracks[id]);
}

void StopMusic(void)
{
    if (!g_audio.ready)
        return;

    if (g_audio.current >= 0)
        StopMusicStream(g_audio.tracks[g_audio.current]);
    g_audio.current = -1;
}

void ShutdownAudio(void)
{
    if (!g_audio.ready)
        return;

    for (int i = 0; i < MUSIC_COUNT; i++)
        UnloadMusicStream(g_audio.tracks[i]);

    for (int i = 0; i < SFX_COUNT; i++)
    {
        SfxBank *b = &g_audio.banks[i];
        for (int v = 0; v < VOICES; v++)
            UnloadSoundAlias(b->voices[v]); 
        UnloadSound(b->source);
    }

    CloseAudioDevice();
    g_audio = (AudioState){0};
}
