/* Connect the native NitroSDK sound driver to the ROM, SPU and PXI. */
#include "snd_runtime.h"

#include <stdio.h>
#include <string.h>

#include "card.h"
#include "snd7_native.h"
#include "spu.h"
#include "window.h"

static SndReply send_reply;

static const uint8_t *driver_segment(void)
{
    unsigned int rom_size;
    const uint8_t *rom = card_rom(&rom_size);
    if (rom_size < 0x40)
        return NULL;
    uint32_t offset, address, length;
    memcpy(&offset, rom + 0x30, sizeof offset);
    memcpy(&address, rom + 0x38, sizeof address);
    memcpy(&length, rom + 0x3c, sizeof length);
    if (address != KHDAYS_SND7_ARM7_RAM || length < KHDAYS_SND7_SEGMENT_OFFSET + KHDAYS_SND7_SEGMENT_SIZE ||
        offset > rom_size || length > rom_size - offset) {
        fprintf(stderr, "sound: unexpected ARM7 autoload region\n");
        return NULL;
    }
    const uint8_t *segment = rom + offset + KHDAYS_SND7_SEGMENT_OFFSET;
    uint32_t hash = 0x811c9dc5;
    for (unsigned int i = 0; i < KHDAYS_SND7_SEGMENT_SIZE; i++)
        hash = (hash ^ segment[i]) * 0x01000193;
    if (hash != KHDAYS_SND7_SEGMENT_FNV1A) {
        fprintf(stderr, "sound: unexpected ARM7 driver checksum\n");
        return NULL;
    }
    return segment;
}

static void run_spu(void *context, uint64_t cycle)
{
    (void)context;
    spu_advance(cycle);
}

static void reply_to_arm9(void *context, uint32_t tag, uint32_t data, uint32_t error)
{
    (void)context;
    send_reply(tag, data, error);
}

int snd_start(SndReply reply, uint64_t cycle)
{
    const uint8_t *segment = driver_segment();
    if (!segment)
        return 0;
    static const KhdaysSnd7Host host = { .run = run_spu, .reply = reply_to_arm9 };
    send_reply = reply;
    khdays_snd7_native_set_ds_base((uintptr_t)khdays_window);
    khdays_snd7_native_set_segment(segment);
    return khdays_snd7_native.start(spu_reset(cycle), &host, cycle);
}
