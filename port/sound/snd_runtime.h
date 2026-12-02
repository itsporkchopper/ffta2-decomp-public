#ifndef PORT_SND_RUNTIME_H
#define PORT_SND_RUNTIME_H

#include <stdint.h>

typedef void (*SndReply)(unsigned int tag, unsigned int data, unsigned int error);
int snd_start(SndReply reply, uint64_t cycle);

#endif
