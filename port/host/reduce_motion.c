/* The system's Reduce motion setting (macOS System Settings, Accessibility,
 * Display: com.apple.universalaccess reduceMotion), for the one-screen
 * kit's motion (port/ui/motion.h). FFTA2_REDUCED_MOTION=1 or 0 overrides
 * it (captures and tests). */
#include "reduce_motion.h"

#include <stdlib.h>

#include <CoreFoundation/CoreFoundation.h>

int host_reduce_motion(void)
{
    const char *forced = getenv("FFTA2_REDUCED_MOTION");
    if (forced && *forced)
        return atoi(forced) != 0;
    Boolean valid = false;
    Boolean on = CFPreferencesGetAppBooleanValue(CFSTR("reduceMotion"), CFSTR("com.apple.universalaccess"), &valid);
    return valid && on;
}
