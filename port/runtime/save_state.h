#ifndef PORT_SAVE_STATE_H
#define PORT_SAVE_STATE_H

#include <stddef.h>

/* Records for the current game. Use a versioned key and encode the bytes
 * explicitly. get returns the record size (0 if absent) and copies only if
 * it fits. Pass size 0 to set to remove a record. set returns 0 or -1. */
size_t save_state_get(const char *key, void *out, size_t capacity);
int save_state_set(const char *key, const void *data, size_t size);

/* Cartridge lifecycle, driven by the native save hooks. The digest is of
 * the encoded cartridge payload for the corresponding logical slot. */
enum { SAVE_STATE_SLOT_COUNT = 3, SAVE_STATE_DIGEST_SIZE = 32 };
int save_state_open(const char *cartridge_path);
void save_state_reset(void);
void save_state_load(unsigned slot, const unsigned char *digest);
int save_state_publish(unsigned slot, const unsigned char *previous,
                       const unsigned char *digest, int from_gameplay);

#endif
