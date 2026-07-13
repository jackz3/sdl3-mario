#ifndef __SOUND_H__
#define __SOUND_H__

#include "util.h"

// #define PAULA_FREQ 3546897

// #define SND_MUS_SONGDEAD  0
// #define SND_MUS_SONGMON   1
// #define SND_MUS_SONGPRES  2
// #define SND_MUS_SONGWIN   3
// #define SND_MUS_SONGLEVEL 4

// #define MAX_SND_MODULES 8

// #define SND_SAMPLE_0    0
// #define SND_SAMPLE_1    1 /* explosion */
// #define SND_SAMPLE_2    2 /* silence */
// #define SND_SAMPLE_3    3 /* bubble */
// #define SND_SAMPLE_4    4 /* chest open */
// #define SND_SAMPLE_5    5 /* bonus */
// #define SND_SAMPLE_6    6 /* 'hop la' */
// #define SND_SAMPLE_7    7 /* broken glass */
// #define SND_SAMPLE_8    8
// #define SND_SAMPLE_9    9
// #define SND_SAMPLE_10  10 /* door */
// #define SND_SAMPLE_11  11 /* monster explosion */
// #define SND_SAMPLE_12  12 /* teleport */
// #define SND_SAMPLE_13  13
// #define SND_SAMPLE_14  14 /* 'yeah' */
// #define SND_SAMPLE_15  15 /* 'youpie' */
// #define SND_SAMPLE_16  16
// #define SND_SAMPLE_19  19
// #define MAX_SND_SAMPLES 20

// typedef struct {
// 	uint16_t offs;
// 	uint16_t size;
// 	uint16_t period;
// } sample_data_t;

extern void snd_init();
extern void snd_stop();
extern void snd_play_song(const char* filename);
extern void snd_play_sfx(const char* filename);

#endif /* __SOUND_H__ */
