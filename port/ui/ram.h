/* Read-only access to game memory and display state for the UI. The
 * runtime implementation (ram.c) goes through window_host; tests supply
 * their own. Views never write game memory. */
#ifndef PORT_UI_RAM_H
#define PORT_UI_RAM_H

#include <stdint.h>

uint32_t ui_read32(uint32_t address);
uint16_t ui_read16(uint32_t address);
uint8_t ui_read8(uint32_t address);
/* An address with OFFSET more bytes readable inside main RAM. */
int ui_in_main_ram(uint32_t address, unsigned int offset);
int ui_top_engine(void); /* the 2D engine on the top screen (0 = A) */

/* Shared UI hosts every menu keeps as roots (text panels, resource loads,
 * numeric windows); views need not list them. */
extern const uint32_t ui_common_roots[];
extern const int ui_common_root_count;
/* 1 when every visible root UiObj in gUiObjectRegistry (0x02130fc8,
 * include/ui_object.h: handler +0, flags +0x78 bit 2 visible) has a handler
 * in ALLOWED or ui_common_roots, and REQUIRED (if nonzero) is visible. */
int ui_roots_only(const uint32_t *allowed, int count, uint32_t required);

#endif
