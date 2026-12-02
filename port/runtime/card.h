/* The game card's ROM interface (card.c). */
#ifndef PORT_CARD_H
#define PORT_CARD_H

int card_load(const char *rom_path);
int card_load_game(const char *path); /* the matching USA ROM */
const unsigned char *card_rom(unsigned int *size);
unsigned int card_romctrl(unsigned int romctrl);       /* ROMCTRL as read */
void card_romctrl_written(unsigned int romctrl, const unsigned char *command);
unsigned int card_read_data(void);                     /* 0x04100010 */
void card_dma_armed(int channel);
void card_dma_disarm(int channel);
void card_dma_run(int channel);                        /* io.c */
unsigned int card_words_left(void);
int card_load_gates(const char *path); /* --card-gates: replay melonDS's load timing */
/* transfer timing (events.c): cycles until the pending block is due (0:
 * none), and the clock's tick that delivers it */
unsigned long long card_next_due(unsigned long long now);
void card_tick(unsigned long long now);

#endif
