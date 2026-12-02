#include "save_hooks.h"

#include <CommonCrypto/CommonDigest.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "arm7.h"
#include "save_state.h"
#include "window.h"

extern khdays_ref SaveData_GetMainBlock(void);
extern int SaveMenu_GetRememberedSlotIndex(void);
extern void khdays_impl_SaveData_ResetBlocksAndInitializeCounters(void);
extern void (*khdays_route_SaveData_ResetBlocksAndInitializeCounters)(void);
extern void khdays_impl_SaveMenu_EncodeMainPayload(khdays_ref, khdays_ref);
extern void (*khdays_route_SaveMenu_EncodeMainPayload)(khdays_ref, khdays_ref);
extern int khdays_impl_SaveMenu_WriteEncodedMainPayload(uint32_t, uint32_t, uint32_t, uint32_t);
extern int (*khdays_route_SaveMenu_WriteEncodedMainPayload)(uint32_t, uint32_t, uint32_t, uint32_t);
extern int khdays_impl_SaveMenu_WriteDirectoryBlock(uint32_t, khdays_ref, uint32_t, uint32_t);
extern int (*khdays_route_SaveMenu_WriteDirectoryBlock)(uint32_t, khdays_ref, uint32_t, uint32_t);
extern unsigned int khdays_impl_SaveMenu_LoadSlot(khdays_ref);
extern unsigned int (*khdays_route_SaveMenu_LoadSlot)(khdays_ref);
extern int khdays_impl_SaveMenu_LoadSlotTwoLinkedPayloads(uint32_t, uint32_t);
extern int (*khdays_route_SaveMenu_LoadSlotTwoLinkedPayloads)(uint32_t, uint32_t);

/* SaveMenu_{GetLatestDirectoryIndex,FindSlotPayloadIndex,WriteEncodedMainPayload}
   select one of two directory copies and map each logical slot to a payload. */
enum {
    DIRECTORY_SIZE = 0xdc,
    ENTRY_OFFSET = 0x2c,
    ENTRY_SIZE = 0x2c,
    PAYLOAD_COUNT = 4,
    PAYLOAD_SIZE = 0x3408,
    PAYLOAD_OFFSET = 2 * DIRECTORY_SIZE,
    SUSPEND_SLOT = 2,
};

typedef struct {
    int bank;
    unsigned char digest[SAVE_STATE_DIGEST_SIZE];
} SlotGeneration;

static const char *save_path;
static khdays_ref encoded_buffer;
static int from_gameplay;
static int pending_bank = -1;

static uint32_t word(const unsigned char *p)
{
    return p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static int valid_directory(const unsigned char *directory)
{
    uint32_t checksum = 0;
    for (int i = 0; i < DIRECTORY_SIZE; i++)
        checksum += DIRECTORY_SIZE - i + (i < 4 ? 0 : (int8_t)directory[i]);
    return directory[8] == 2 && directory[9] == 0 && word(directory) == checksum;
}

static void read_generations(SlotGeneration slots[SAVE_STATE_SLOT_COUNT])
{
    for (unsigned slot = 0; slot < SAVE_STATE_SLOT_COUNT; slot++)
        slots[slot].bank = -1;

    unsigned int size;
    const unsigned char *image = arm7_save_image(&size);
    if (!image || size < PAYLOAD_OFFSET + PAYLOAD_COUNT * PAYLOAD_SIZE)
        return;
    const unsigned char *directory = image;
    if (word(image + 4) <= word(image + DIRECTORY_SIZE + 4))
        directory += DIRECTORY_SIZE;
    if (!valid_directory(directory))
        return;
    for (int bank = 0; bank < PAYLOAD_COUNT; bank++) {
        const unsigned char *entry = directory + ENTRY_OFFSET + bank * ENTRY_SIZE;
        unsigned slot = entry[6];
        if (!entry[4] || entry[5] || slot >= SAVE_STATE_SLOT_COUNT || slots[slot].bank >= 0)
            continue;
        const unsigned char *payload = image + PAYLOAD_OFFSET + bank * PAYLOAD_SIZE;
        slots[slot].bank = bank;
        CC_SHA256(payload, PAYLOAD_SIZE, slots[slot].digest);
    }
}

static void load_generation(unsigned slot)
{
    SlotGeneration slots[SAVE_STATE_SLOT_COUNT];
    read_generations(slots);
    if (slot >= SAVE_STATE_SLOT_COUNT || slots[slot].bank < 0)
        save_state_reset();
    else
        save_state_load(slot, slots[slot].digest);
}

static void reset_game(void)
{
    khdays_impl_SaveData_ResetBlocksAndInitializeCounters();
    save_state_reset();
    encoded_buffer = 0;
    pending_bank = -1;
}

static void encode_payload(khdays_ref encoded, khdays_ref source)
{
    pending_bank = -1;
    encoded_buffer = encoded;
    /* Two stock paths edit a decoded payload from disk to set flags. Those
       writes carry forward that slot's sidecar, even while another is active. */
    from_gameplay = source == SaveData_GetMainBlock();
    khdays_impl_SaveMenu_EncodeMainPayload(encoded, source);
}

static int write_payload(uint32_t task, uint32_t bank, uint32_t encoded, uint32_t lock)
{
    int result = khdays_impl_SaveMenu_WriteEncodedMainPayload(task, bank, encoded, lock);
    pending_bank = !result && encoded == encoded_buffer && bank < PAYLOAD_COUNT ? (int)bank : -1;
    encoded_buffer = 0;
    return result;
}

static int write_directory(uint32_t task, khdays_ref block, uint32_t index, uint32_t lock)
{
    SlotGeneration before[SAVE_STATE_SLOT_COUNT], after[SAVE_STATE_SLOT_COUNT];
    if (pending_bank >= 0)
        read_generations(before);
    int result = khdays_impl_SaveMenu_WriteDirectoryBlock(task, block, index, lock);
    if (result) {
        pending_bank = -1;
        return result;
    }
    if (pending_bank < 0)
        return result;
    read_generations(after);
    for (unsigned slot = 0; slot < SAVE_STATE_SLOT_COUNT; slot++) {
        if (after[slot].bank != pending_bank || before[slot].bank == pending_bank)
            continue;
        const unsigned char *previous = before[slot].bank >= 0 ? before[slot].digest : NULL;
        if (save_state_publish(slot, previous, after[slot].digest, from_gameplay) != 0)
            fprintf(stderr, "save state: could not write %s.state: %s\n", save_path, strerror(errno));
        pending_bank = -1;
        break;
    }
    return result;
}

static unsigned int load_slot(khdays_ref task)
{
    unsigned int result = khdays_impl_SaveMenu_LoadSlot(task);
    if (result == 1)
        load_generation((unsigned)SaveMenu_GetRememberedSlotIndex());
    return result;
}

static int load_suspend(uint32_t task, uint32_t lock)
{
    int result = khdays_impl_SaveMenu_LoadSlotTwoLinkedPayloads(task, lock);
    if (!result)
        load_generation(SUSPEND_SLOT);
    return result;
}

void save_hooks_install(const char *cartridge_path)
{
    save_path = cartridge_path;
    if (save_state_open(cartridge_path) != 0)
        fprintf(stderr, "save state: could not open %s.state: %s\n", save_path, strerror(errno));
    khdays_route_SaveData_ResetBlocksAndInitializeCounters = reset_game;
    khdays_route_SaveMenu_EncodeMainPayload = encode_payload;
    khdays_route_SaveMenu_WriteEncodedMainPayload = write_payload;
    khdays_route_SaveMenu_WriteDirectoryBlock = write_directory;
    khdays_route_SaveMenu_LoadSlot = load_slot;
    khdays_route_SaveMenu_LoadSlotTwoLinkedPayloads = load_suspend;
}
