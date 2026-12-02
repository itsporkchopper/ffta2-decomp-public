/* One-screen views: each designs the 640x360 canvas for the scenes it
 * claims (docs/superpowers/specs/2026-12-01-onescreen-ui-design.md, section
 * 4). A view reads game memory and never writes it. */
#ifndef PORT_UI_VIEW_H
#define PORT_UI_VIEW_H

#include "canvas.h"
#include "scene.h"

typedef enum { UI_POINTER_DOWN, UI_POINTER_MOVE, UI_POINTER_UP, UI_KEYS } UiEventKind;
typedef struct {
    UiEventKind kind;
    float x, y;          /* canvas coordinates for pointer events */
    unsigned int keys;   /* DS key bits for UI_KEYS (as io_set_keys plus X/Y at bits 10-11) */
} UiEvent;

/* What a view asks of the presentation for this frame. */
typedef struct {
    int backdrop_3d;          /* draw the widened 3D room under the canvas */
    int keep_2d;              /* keep engine A's 2D layers in it (story scenes) */
    int keep_ui;              /* keep the game's own UI layer in it (pass-through) */
    unsigned int backdrop;    /* RGBA fill under everything else */
} ViewFrame;

typedef struct View {
    const char *name;
    int (*match)(const SceneState *scene);
    void (*build)(const SceneState *scene, Canvas *canvas, ViewFrame *frame);
    /* Returns 1 when the view consumed the event. */
    int (*input)(const SceneState *scene, const UiEvent *event);
    /* not a designed view: the scene shown with the game's own UI, so a
     * family's undesigned states keep its geometry (counted as fallback) */
    int passthrough;
} View;

void ui_register_view(const View *view);
const View *ui_active_view(void);

#endif
