/* The two 2D engines (GBATEK "DS Video"): the CPU reference renderer. Each
 * line is drawn when the beam reaches it, from the registers as they are
 * then, so whatever the game changes in an HBlank handler lands on the
 * next line as on the DS. */
#ifndef PORT_GPU2D_H
#define PORT_GPU2D_H

#include "gpu_compose.h"

#define GPU_W 256
#define GPU_H 192

/* engine 0 is A (main), 1 is B (sub); pixels are the DS's output, 6 bits a
 * channel (red in bits 0-5, green 6-11, blue 12-17) */
extern unsigned int gpu2d_frame[2][GPU_H][GPU_W];
extern ComposeFrame gpu2d_compose_frame; /* latched at each visible HBlank */

void gpu2d_reset(void);
void gpu2d_line(int line);       /* draw line LINE of both engines (0-191) */
void gpu2d_vblank(void);         /* finish display capture */
/* Latch the affine reference points affected by a visible-line register write. */
void gpu2d_reference_written(unsigned int offset, unsigned int size);
int gpu2d_top_engine(void);      /* the engine on the top screen (POWCNT1 bit 15) */
/* both screens, top above bottom, as 8-bit RGB (256 x 384 x 3) */
void gpu2d_screens_rgb(unsigned char *out);

#endif
