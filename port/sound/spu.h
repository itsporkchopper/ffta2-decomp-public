#ifndef PORT_SPU_H
#define PORT_SPU_H

#include <stdint.h>
#include "channels.h"

enum { SPU_SAMPLE_RATE = 32728, SPU_CHANNELS = 2 };
typedef void (*SpuOutput)(const int16_t *samples, unsigned int frames);

KhdaysSoundHw *spu_reset(uint64_t cycle);
void spu_advance(uint64_t cycle);
void spu_set_output(SpuOutput output);
int spu_open_wave(const char *path); /* staged stereo PCM16 */
int spu_finish_wave(void); /* publish a completed capture; 1 on success or no capture */

#endif
