#include "gameplay_overlay.h"

#import <AppKit/AppKit.h>

@interface GameplayOverlay : NSView
- (instancetype)initWithSettings:(AppSettings *)settings overrides:(GameplayOverrides)overrides;
@property (nonatomic, readonly) BOOL closing;
@property (nonatomic, readonly) NSButton *doneButton;
@end

@implementation GameplayOverlay {
    AppSettings *_settings;
    NSTextField *_statusText;
    NSButton *_doneButton;
    BOOL _closing;
}

@synthesize closing = _closing;
@synthesize doneButton = _doneButton;

- (void)closePanel:(id)sender
{
    (void)sender;
    _closing = YES;
}

- (void)cancelOperation:(id)sender
{
    [self closePanel:sender];
}

- (void)toggleOption:(NSButton *)button
{
    unsigned id = (unsigned)button.tag;
    if (app_save_gameplay_option(_settings, id, button.state == NSControlStateValueOn)) {
        GameplayOptions saved = gameplay_resolve_options(_settings->gameplay, (GameplayOverrides){0});
        button.state = (saved & gameplay_option_bit(id)) ? NSControlStateValueOn : NSControlStateValueOff;
        _statusText.stringValue = @"Could not save Settings.plist.";
        _statusText.textColor = NSColor.systemRedColor;
        return;
    }
    _statusText.stringValue = @"Saved. Reopen the app to apply changes.";
    _statusText.textColor = NSColor.secondaryLabelColor;
}

- (instancetype)initWithSettings:(AppSettings *)settings overrides:(GameplayOverrides)overrides
{
    self = [super initWithFrame:NSZeroRect];
    if (!self)
        return nil;

    _settings = settings;
    self.translatesAutoresizingMaskIntoConstraints = NO;
    self.wantsLayer = YES;
    self.layer.backgroundColor = [NSColor colorWithWhite:0 alpha:0.58].CGColor;

    NSVisualEffectView *card = [[NSVisualEffectView alloc] initWithFrame:NSZeroRect];
    card.translatesAutoresizingMaskIntoConstraints = NO;
    card.material = NSVisualEffectMaterialWindowBackground;
    card.blendingMode = NSVisualEffectBlendingModeWithinWindow;
    card.state = NSVisualEffectStateActive;
    card.wantsLayer = YES;
    card.layer.cornerRadius = 14;
    card.layer.masksToBounds = YES;
    [self addSubview:card];

    NSTextField *title = [NSTextField labelWithString:@"Gameplay options"];
    title.font = [NSFont systemFontOfSize:22 weight:NSFontWeightSemibold];
    [title setAccessibilityRole:NSAccessibilityHeadingRole];
    title.translatesAutoresizingMaskIntoConstraints = NO;
    [card addSubview:title];

    NSButton *close = [NSButton buttonWithTitle:@"Done" target:self action:@selector(closePanel:)];
    close.bezelStyle = NSBezelStyleRounded;
    close.keyEquivalent = @"\033";
    _doneButton = close;
    close.translatesAutoresizingMaskIntoConstraints = NO;
    [card addSubview:close];

    NSTabView *tabs = [[NSTabView alloc] initWithFrame:NSZeroRect];
    tabs.translatesAutoresizingMaskIntoConstraints = NO;
    [card addSubview:tabs];
    NSArray<NSString *> *groups = @[@"Presentation", @"Battle", @"Party", @"Quests", @"Shops"];
    GameplayOptions saved = gameplay_resolve_options(settings->gameplay, (GameplayOverrides){0});
    for (unsigned group = 0; group < GAMEPLAY_GROUP_COUNT; ++group) {
        NSTabViewItem *tab = [[NSTabViewItem alloc] initWithIdentifier:@(group)];
        tab.label = groups[group];
        NSScrollView *scroll = [[NSScrollView alloc] initWithFrame:NSZeroRect];
        scroll.hasVerticalScroller = YES;
        scroll.autohidesScrollers = YES;
        scroll.drawsBackground = NO;

        NSStackView *rows = [[NSStackView alloc] initWithFrame:NSZeroRect];
        rows.orientation = NSUserInterfaceLayoutOrientationVertical;
        rows.alignment = NSLayoutAttributeLeading;
        rows.spacing = 5;
        rows.translatesAutoresizingMaskIntoConstraints = NO;
        scroll.documentView = rows;
        [NSLayoutConstraint activateConstraints:@[
            [rows.leadingAnchor constraintEqualToAnchor:scroll.contentView.leadingAnchor],
            [rows.topAnchor constraintEqualToAnchor:scroll.contentView.topAnchor constant:6],
            [rows.widthAnchor constraintEqualToAnchor:scroll.contentView.widthAnchor],
        ]];
        for (unsigned id = 0; id < GAMEPLAY_OPTION_COUNT; ++id) {
            if (gameplay_options[id].group != group)
                continue;
            GameplayOptions bit = gameplay_option_bit(id);
            NSView *row = [[NSView alloc] initWithFrame:NSZeroRect];
            row.translatesAutoresizingMaskIntoConstraints = NO;
            NSButton *button = [NSButton checkboxWithTitle:@(gameplay_options[id].label)
                                                      target:self action:@selector(toggleOption:)];
            button.tag = id;
            button.state = (saved & bit) ? NSControlStateValueOn : NSControlStateValueOff;
            button.translatesAutoresizingMaskIntoConstraints = NO;
            [row addSubview:button];

            NSString *override = (overrides.values & bit) ? @"CLI override on" : @"CLI override off";
            NSTextField *detail = [NSTextField labelWithString:(overrides.specified & bit) ? override : @""];
            detail.font = [NSFont systemFontOfSize:11];
            detail.textColor = NSColor.secondaryLabelColor;
            detail.translatesAutoresizingMaskIntoConstraints = NO;
            [detail setContentCompressionResistancePriority:NSLayoutPriorityRequired forOrientation:NSLayoutConstraintOrientationHorizontal];
            [row addSubview:detail];
            [rows addArrangedSubview:row];
            [NSLayoutConstraint activateConstraints:@[
                [row.widthAnchor constraintEqualToAnchor:rows.widthAnchor],
                [row.heightAnchor constraintEqualToConstant:26],
                [button.leadingAnchor constraintEqualToAnchor:row.leadingAnchor constant:10],
                [button.centerYAnchor constraintEqualToAnchor:row.centerYAnchor],
                [button.trailingAnchor constraintLessThanOrEqualToAnchor:detail.leadingAnchor constant:-8],
                [detail.trailingAnchor constraintEqualToAnchor:row.trailingAnchor constant:-10],
                [detail.centerYAnchor constraintEqualToAnchor:row.centerYAnchor],
            ]];
        }
        tab.view = scroll;
        [tabs addTabViewItem:tab];
    }
    _statusText = [NSTextField labelWithString:@"Saved options apply the next time you open the app."];
    _statusText.textColor = NSColor.secondaryLabelColor;
    _statusText.lineBreakMode = NSLineBreakByTruncatingTail;
    _statusText.translatesAutoresizingMaskIntoConstraints = NO;
    [card addSubview:_statusText];

    NSLayoutConstraint *width = [card.widthAnchor constraintEqualToConstant:580];
    NSLayoutConstraint *height = [card.heightAnchor constraintEqualToConstant:426];
    width.priority = height.priority = NSLayoutPriorityDefaultHigh;
    [NSLayoutConstraint activateConstraints:@[
        width, height,
        [card.centerXAnchor constraintEqualToAnchor:self.centerXAnchor],
        [card.centerYAnchor constraintEqualToAnchor:self.centerYAnchor],
        [card.leadingAnchor constraintGreaterThanOrEqualToAnchor:self.leadingAnchor constant:12],
        [card.topAnchor constraintGreaterThanOrEqualToAnchor:self.topAnchor constant:12],
        [title.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:20],
        [title.topAnchor constraintEqualToAnchor:card.topAnchor constant:16],
        [title.trailingAnchor constraintLessThanOrEqualToAnchor:close.leadingAnchor constant:-10],
        [close.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-20],
        [close.centerYAnchor constraintEqualToAnchor:title.centerYAnchor],
        [tabs.topAnchor constraintEqualToAnchor:title.bottomAnchor constant:12],
        [tabs.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:16],
        [tabs.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-16],
        [tabs.bottomAnchor constraintEqualToAnchor:_statusText.topAnchor constant:-10],
        [_statusText.leadingAnchor constraintEqualToAnchor:card.leadingAnchor constant:20],
        [_statusText.trailingAnchor constraintEqualToAnchor:card.trailingAnchor constant:-20],
        [_statusText.bottomAnchor constraintEqualToAnchor:card.bottomAnchor constant:-14],
    ]];
    return self;
}
@end

static GameplayOverlay *overlay;
static __weak NSResponder *previous_focus;

int gameplay_overlay_open(SDL_Window *window, AppSettings *settings, GameplayOverrides cli)
{
    @autoreleasepool {
        NSWindow *native = (__bridge NSWindow *)SDL_GetPointerProperty(
            SDL_GetWindowProperties(window), SDL_PROP_WINDOW_COCOA_WINDOW_POINTER, NULL);
        NSView *content = native.contentView;
        if (!content)
            return -1;
        app_load_gameplay_settings(settings);
        overlay = [[GameplayOverlay alloc] initWithSettings:settings overrides:cli];
        previous_focus = native.firstResponder;
        [content addSubview:overlay positioned:NSWindowAbove relativeTo:nil];
        [NSLayoutConstraint activateConstraints:@[
            [overlay.leadingAnchor constraintEqualToAnchor:content.leadingAnchor],
            [overlay.trailingAnchor constraintEqualToAnchor:content.trailingAnchor],
            [overlay.topAnchor constraintEqualToAnchor:content.topAnchor],
            [overlay.bottomAnchor constraintEqualToAnchor:content.bottomAnchor],
        ]];
        [content layoutSubtreeIfNeeded];
        [native recalculateKeyViewLoop];
        [native makeFirstResponder:overlay.doneButton];
        [native displayIfNeeded];
        return 0;
    }
}

int gameplay_overlay_should_close(void)
{
    return overlay.closing;
}

void gameplay_overlay_close(void)
{
    @autoreleasepool {
        NSWindow *native = overlay.window;
        [overlay removeFromSuperview];
        [native recalculateKeyViewLoop];
        [native makeFirstResponder:previous_focus];
        overlay = nil;
        previous_focus = nil;
    }
}
