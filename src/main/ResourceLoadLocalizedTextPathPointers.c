#include "types.h"

extern char gResourceLoadLocalizedFreePaperTextArchivePathFormatStorage[];
extern char gResourceLoadLocalizedFreePaperTextIndexPathFormatStorage[];
extern char gResourceLoadLocalizedQuestTextArchivePathFormatStorage[];
extern char gResourceLoadLocalizedQuestTextIndexPathFormatStorage[];
extern char gResourceLoadLocalizedTextArchiveSelector4PathFormatStorage[];
extern char gResourceLoadLocalizedTextIndexSelector1PathFormatStorage[];

const char *gResourceLoadLocalizedTextPathFormats[6] = {
    gResourceLoadLocalizedQuestTextIndexPathFormatStorage,
    gResourceLoadLocalizedTextIndexSelector1PathFormatStorage,
    gResourceLoadLocalizedFreePaperTextIndexPathFormatStorage,
    gResourceLoadLocalizedQuestTextArchivePathFormatStorage,
    gResourceLoadLocalizedTextArchiveSelector4PathFormatStorage,
    gResourceLoadLocalizedFreePaperTextArchivePathFormatStorage,
};
