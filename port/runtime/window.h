/* The window: one reserved range in which every DS address is an offset
 * (docs/native/design.md "Runtime"). */
#ifndef PORT_WINDOW_H
#define PORT_WINDOW_H

#include <stddef.h>
#include "khdays_references.h"

#define WINDOW_SIZE 0x100000000ull
#define MAIN_RAM 0x02000000u
#define MAIN_RAM_SIZE 0x00400000u
#define MAIN_RAM_END 0x03000000u /* mirrors to here */
#define ITCM 0x01ff8000u
#define ITCM_SIZE 0x8000u
#define DTCM 0x027e0000u
#define DTCM_SIZE 0x4000u
#define STACKS 0x0c000000u
#define STACKS_SIZE 0x04000000u

int window_init(void);
int window_map(khdays_ref at, size_t size); /* plain memory, committed on use */
int window_range_accessible(khdays_ref at, size_t size, int writable);
void *window_host(khdays_ref r, size_t size); /* translate an address in an established mapping */
int window_load_file(khdays_ref at, const char *path, size_t max);

#endif
