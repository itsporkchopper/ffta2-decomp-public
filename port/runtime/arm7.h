/* The ARM7's services, answered on the host (arm7.c). */
#ifndef PORT_ARM7_H
#define PORT_ARM7_H

int arm7_reset(const char *save_path, int sound);
void arm7_receive(unsigned int word);                        /* a word the ARM9 sent */
void arm7_sync_written(unsigned int value, int irq_request);  /* IPCSYNC output */
void arm7_frame(void);                                        /* once a frame, at VBlank */
unsigned long long arm7_next_due(unsigned long long now);    /* cycles until a sound alarm, or 0 */
void arm7_tick(unsigned long long now);                     /* deliver sound alarms due now */
void arm7_set_touch(int touched, int x, int y);               /* screen pixels */
void arm7_set_xy(unsigned int buttons);                       /* X (bit 0), Y (bit 1) */
/* the VBlank count at 027ffc3c; frozen: it stays at COUNT until set again
 * (a replay that sets every value the DS read) */
void arm7_set_vblank(unsigned int count, int frozen);
/* the sound shared work's player status (bit n: player n playing), as a
 * replay recorded it: without the ARM7's sequencer a sound would never end */
void arm7_set_player_status(unsigned int status);
void arm7_set_rtc(int year, int month, int day, int hour, int minute, int second);
const unsigned char *arm7_save_image(unsigned int *size);     /* last committed backup */

#endif
