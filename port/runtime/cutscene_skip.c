#include "gameplay_qol.h"

#include <stdint.h>

#include "window.h"

extern int (*khdays_route_Obj_StepWindowTextAndChoiceState)(khdays_ref text);
extern int khdays_impl_Obj_StepWindowTextAndChoiceState(khdays_ref text);
extern uint32_t (*khdays_route_Pad_GetPressed)(void);
extern uint32_t khdays_impl_Pad_GetPressed(void);
extern uint32_t Pad_GetHeld(void);
extern khdays_ref Obj_FindById(int id);

enum {
    START_BUTTON = 8, CONFIRM_BUTTON = 1,
    SCENE_ID = 0x02126160, SCENE_SUBMODE = 0x0212615c, EVENT_SCENE = 2, CLASSROOM_SCENE = 7,
    EVENT_MANAGER = 0x0212eec8, QUEUE_PHASE = 0x0212ef06, SCRIPT_RUNNING = 3,
    EVENT_THREADS = 13, TASK_TYPE = 3, TASK_CONTEXT = 8, TASK_CALLBACK = 0x10,
    CONTEXT_PARENT = 0, CONTEXT_TASK = 4, CONTEXT_WAIT = 8, CONTEXT_CHILD_FINISHED = 0x0c,
    CONTEXT_STATE = 0x0d, CONTEXT_ARGUMENT_MODE = 0x10, CONTEXT_WAIT_CALLBACK = 0x1c,
    WAIT_FRAMES = 0x12, WAIT_CHILD = 0x13, WAIT_PREDICATE = 0x15, CAMERA_WAIT = 0x020956f4,
    STORY_MESSAGE = 0x0209a114, ARGUMENT_MESSAGE = 0x0209a46c, SLIDING_MESSAGE = 0x02099f1c,
    CUSTOM_MESSAGE = 0x400, CHILD_WINDOW_OPEN = 2,
    OBJECT_LIST = 0x021299ec, CURRENT_OBJECT = 0x021299f0, OBJECT_ID = 8, OBJECT_KIND = 0x0c,
    FRAMED_WINDOW = 1, TEXT_OFFSET = 0x274, TEXT_STATE = 0x14, CHOICE_COUNT = 0xa4, TEXT_FLAGS = 0xdc,
    TEXT_REVEALING = 1, TEXT_WAITING_PAGE = 2, TEXT_TIMED_PAUSE = 5, TEXT_CHOOSING = 7,
    TEXT_INPUT_SUPPRESSED = 2,
};

static int enabled;
static int inject_confirm;

static uint8_t read_byte(khdays_ref address)
{
    return *(const uint8_t *)window_host(address, sizeof(uint8_t));
}

static uint16_t read_halfword(khdays_ref address)
{
    return *(const uint16_t *)window_host(address, sizeof(uint16_t));
}

static uint32_t read_word(khdays_ref address)
{
    return *(const uint32_t *)window_host(address, sizeof(uint32_t));
}

static khdays_ref task_context(khdays_ref task)
{
    return task && task != UINT32_MAX ? read_word(task + TASK_CONTEXT) : 0;
}

static khdays_ref skippable_scene_manager(void)
{
    if (!enabled || Pad_GetHeld() != START_BUTTON || read_byte(QUEUE_PHASE) != SCRIPT_RUNNING ||
        read_halfword(SCENE_SUBMODE) != 0)
        return 0;

    int scene = read_halfword(SCENE_ID);
    if (scene != EVENT_SCENE && scene != CLASSROOM_SCENE)
        return 0;
    khdays_ref manager = read_word(EVENT_MANAGER);
    return manager && task_context(read_word(manager)) ? manager : 0;
}

static int story_dialogue_window_id(khdays_ref parent)
{
    if (!parent || read_byte(parent + CONTEXT_STATE) != WAIT_CHILD ||
        read_byte(parent + CONTEXT_CHILD_FINISHED))
        return -1;

    khdays_ref task = read_word(parent + CONTEXT_WAIT);
    khdays_ref child = task_context(task);
    if (!child || read_byte(task + TASK_TYPE) != 0 || read_word(child + CONTEXT_PARENT) != parent ||
        read_word(child + CONTEXT_TASK) != task || read_byte(child + CONTEXT_STATE) != CHILD_WINDOW_OPEN)
        return -1;

    khdays_ref callback = read_word(task + TASK_CALLBACK);
    if (callback != STORY_MESSAGE && callback != SLIDING_MESSAGE &&
        (callback != ARGUMENT_MESSAGE || read_halfword(child + CONTEXT_ARGUMENT_MODE) != CUSTOM_MESSAGE))
        return -1;
    return (int32_t)read_word(child + CONTEXT_WAIT);
}

static int allows_advance(khdays_ref text)
{
    uint32_t state = read_word(text + TEXT_STATE);
    return (state == TEXT_REVEALING || state == TEXT_WAITING_PAGE) && !read_byte(text + CHOICE_COUNT) &&
           !(read_word(text + TEXT_FLAGS) & TEXT_INPUT_SUPPRESSED);
}

static int is_story_dialogue(khdays_ref manager, khdays_ref text)
{
    khdays_ref window = read_word(text);
    if (!window || text != window + TEXT_OFFSET || read_word(window + OBJECT_KIND) > FRAMED_WINDOW)
        return 0;

    int id = (int32_t)read_word(window + OBJECT_ID);
    if (id < 0)
        return 0;
    for (int i = 0; i < EVENT_THREADS; ++i) {
        khdays_ref parent = task_context(read_word(manager + i * sizeof(khdays_ref)));
        if (story_dialogue_window_id(parent) == id)
            return 1;
    }
    return 0;
}

static uint32_t get_pressed_with_story_advance(void)
{
    uint32_t pressed = khdays_impl_Pad_GetPressed();
    if (inject_confirm) {
        inject_confirm = 0;
        pressed |= CONFIRM_BUTTON;
    }
    return pressed;
}

static int choice_is_open(void)
{
    khdays_ref window = read_word(CURRENT_OBJECT);
    if (!window)
        return 0;
    if (read_word(window + OBJECT_KIND) > FRAMED_WINDOW)
        return 1;
    khdays_ref text = window + TEXT_OFFSET;
    return read_byte(text + CHOICE_COUNT) || read_word(text + TEXT_STATE) == TEXT_CHOOSING;
}

static int advance_story_text(khdays_ref text)
{
    khdays_ref manager = skippable_scene_manager();
    if (!manager || !allows_advance(text) || choice_is_open() || !is_story_dialogue(manager, text))
        return khdays_impl_Obj_StepWindowTextAndChoiceState(text);

    /* The first input read in the stock step consumes the synthetic A. */
    inject_confirm = 1;
    int result = khdays_impl_Obj_StepWindowTextAndChoiceState(text);
    inject_confirm = 0;
    return result;
}

int gameplay_cutscene_fast_forward_active(void)
{
    khdays_ref manager = skippable_scene_manager();
    if (!manager || choice_is_open())
        return 0;

    khdays_ref primary = task_context(read_word(manager));
    if (!primary)
        return 0;
    uint8_t state = read_byte(primary + CONTEXT_STATE);
    if (state == WAIT_FRAMES)
        return (int32_t)read_word(primary + CONTEXT_WAIT) > 0;
    if (state == WAIT_PREDICATE)
        return read_word(primary + CONTEXT_WAIT_CALLBACK) == CAMERA_WAIT;

    int id = story_dialogue_window_id(primary);
    if (id < 0 || !read_word(OBJECT_LIST))
        return 0;
    khdays_ref window = Obj_FindById(id);
    if (!window || read_word(window + OBJECT_KIND) > FRAMED_WINDOW)
        return 0;
    khdays_ref text = window + TEXT_OFFSET;
    uint32_t text_state = read_word(text + TEXT_STATE);
    return text_state <= TEXT_TIMED_PAUSE && !read_byte(text + CHOICE_COUNT) &&
           !(read_word(text + TEXT_FLAGS) & TEXT_INPUT_SUPPRESSED);
}

void gameplay_install_skip_cutscenes(void)
{
    enabled = 1;
    khdays_route_Obj_StepWindowTextAndChoiceState = advance_story_text;
    khdays_route_Pad_GetPressed = get_pressed_with_story_advance;
}
