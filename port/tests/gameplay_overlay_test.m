#import <AppKit/AppKit.h>
#include <SDL3/SDL.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "gameplay_overlay.h"

#define GAMEPLAY_OPTION(id, flag, label, category, fallback, install) void install(void) {}
#include "gameplay_options.def"
#undef GAMEPLAY_OPTION

int card_load_game(const char *path)
{
    (void)path;
    abort();
}

static NSView *find_view(NSView *root, Class type)
{
    if ([root isKindOfClass:type])
        return root;
    for (NSView *child in root.subviews) {
        NSView *found = find_view(child, type);
        if (found)
            return found;
    }
    return nil;
}

static NSButton *find_button(NSView *root, NSString *title)
{
    if ([root isKindOfClass:NSButton.class] && [((NSButton *)root).title isEqualToString:title])
        return (NSButton *)root;
    for (NSView *child in root.subviews) {
        NSButton *found = find_button(child, title);
        if (found)
            return found;
    }
    return nil;
}

int main(void)
{
    @autoreleasepool {
        char directory[] = "/tmp/ffta2-gameplay-overlay.XXXXXX";
        assert(mkdtemp(directory));
        assert(!setenv("FFTA2_PREFS_DIR", directory, 1));
        assert(SDL_Init(SDL_INIT_VIDEO));
        SDL_Window *window = SDL_CreateWindow("Options test", 512, 768, SDL_WINDOW_HIDDEN);
        assert(window);
        NSWindow *native = (__bridge NSWindow *)SDL_GetPointerProperty(
            SDL_GetWindowProperties(window), SDL_PROP_WINDOW_COCOA_WINDOW_POINTER, NULL);
        NSUInteger before = native.contentView.subviews.count;

        AppSettings settings = {0};
        GameplayOverrides cli = {0};
        assert(gameplay_parse_option("--no-double-ap", &cli));
        assert(!gameplay_overlay_open(window, &settings, cli));
        NSView *overlay = native.contentView.subviews.lastObject;
        assert(native.contentView.subviews.count == before + 1);
        NSTabView *tabs = (NSTabView *)find_view(overlay, NSTabView.class);
        assert(tabs.numberOfTabViewItems == GAMEPLAY_GROUP_COUNT);
        for (unsigned i = 0; i < GAMEPLAY_OPTION_COUNT; ++i) {
            NSView *tab = tabs.tabViewItems[gameplay_options[i].group].view;
            NSButton *button = find_button(tab, @(gameplay_options[i].label));
            assert(button && button.tag == i);
        }

        [tabs selectTabViewItemAtIndex:GAMEPLAY_GROUP_party];
        [native.contentView layoutSubtreeIfNeeded];
        NSButton *doubleAP = find_button(overlay, @(gameplay_options[GAMEPLAY_double_ap].label));
        assert(doubleAP && doubleAP.frame.size.width > 0 && doubleAP.frame.size.height > 0);
        assert(doubleAP.state == NSControlStateValueOff);
        [doubleAP performClick:nil];
        assert(doubleAP.state == NSControlStateValueOn);
        assert(settings.gameplay.values & gameplay_option_bit(GAMEPLAY_double_ap));
        assert(!(gameplay_resolve_options(settings.gameplay, cli) & gameplay_option_bit(GAMEPLAY_double_ap)));

        NSButton *done = find_button(overlay, @"Done");
        assert(done && !gameplay_overlay_should_close());
        [done performClick:nil];
        assert(gameplay_overlay_should_close());
        gameplay_overlay_close();
        assert(native.contentView.subviews.count == before);
        assert(!gameplay_overlay_open(window, &settings, cli));
        tabs = (NSTabView *)find_view(native.contentView.subviews.lastObject, NSTabView.class);
        [tabs selectTabViewItemAtIndex:GAMEPLAY_GROUP_party];
        assert(find_button(tabs.selectedTabViewItem.view, @(gameplay_options[GAMEPLAY_double_ap].label)).state == NSControlStateValueOn);
        gameplay_overlay_close();

        char path[PATH_MAX];
        snprintf(path, sizeof path, "%s/Settings.plist", directory);
        assert(!unlink(path));
        snprintf(path, sizeof path, "%s/Settings.lock", directory);
        assert(!unlink(path));
        assert(!rmdir(directory));
        SDL_DestroyWindow(window);
        SDL_Quit();
    }
    puts("Gameplay options overlay and standard controls: OK");
    return 0;
}
