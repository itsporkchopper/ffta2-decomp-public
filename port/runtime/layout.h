#ifndef PORT_SCREEN_LAYOUT_H
#define PORT_SCREEN_LAYOUT_H

typedef enum {
    LAYOUT_STACKED, LAYOUT_BOOT, LAYOUT_TITLE, LAYOUT_NAME, LAYOUT_EVENT,
    LAYOUT_BATTLE, LAYOUT_RESULTS, LAYOUT_WORLD, LAYOUT_AREA, LAYOUT_MENU,
    LAYOUT_SAVE, LAYOUT_QUEST_LIST, LAYOUT_DUAL_SCREEN_EFFECT, LAYOUT_LOADING,
    LAYOUT_AUCTION, LAYOUT_MINI_MAP, LAYOUT_CREDITS, LAYOUT_BATTLE_WIDE, LAYOUT_UNKNOWN,
} LayoutKind;

typedef struct { int x, y, w, h; } ViewRect;

typedef struct {
    LayoutKind kind;
    int width, height;
    ViewRect screen[2]; /* physical DS screens: top, bottom */
} ScreenLayout;

typedef struct {
    ScreenLayout layout;
    ViewRect area;
    int width, height;
    unsigned int wide_scale;
} ScreenPresentation;

ScreenLayout screen_layout_make(LayoutKind kind, int primary_screen);
ViewRect screen_layout_fit(const ScreenLayout *layout, int width, int height);
ViewRect screen_layout_panel(const ScreenLayout *layout, ViewRect area, int screen);
ScreenPresentation screen_presentation_make(const ScreenLayout *layout, int width, int height,
                                             unsigned int wide_scale);
int screen_presentation_same_touch(const ScreenPresentation *a, const ScreenPresentation *b);
int screen_presentation_touch(const ScreenPresentation *presentation, int width, int height,
                              float x, float y, int *tx, int *ty);

ScreenLayout screen_layout_current(int one_screen);
int screen_layout_battle_active(void);
int screen_layout_check(unsigned long long physical_frame);
LayoutKind screen_layout_identify(void); /* main's classifier, for the wide UI's parity check */

#endif
