/* Story-family state the one-screen views read from RAM only: where the
 * Scion summons' dual-screen effect is (docs/native/views/remaining.md
 * section 4). */
#ifndef PORT_UI_READ_STORY_H
#define PORT_UI_READ_STORY_H

typedef enum {
    SCION_NONE,       /* no effect running (status not 3) */
    SCION_FADING,     /* started: the battle still drawn, fading out (DSR:182-230) */
    SCION_BLACK,      /* blacked out, the scene's tasks paused, sub display released (DSR:233-250) */
    SCION_RUNNING,    /* the effect renders across both screens (DSR:251-280) */
    SCION_RESTORING,  /* the effect ended: the battle being restored and faded in (DSR:281-325) */
} ScionPhase;

ScionPhase scion_phase(void);

#endif
