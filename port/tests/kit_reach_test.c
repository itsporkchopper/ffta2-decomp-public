/* Files no game path or kit name list reaches, found by classifying every
 * master/pc.bin entry the kit's tests and catalog never look up
 * (docs/native/kit.md, "Every file the game opens"): each still loads
 * through an existing kit call.
 * kit_reach_test ROM */
#include <stdio.h>
#include <string.h>

#include "kit.h"
#include "kit_assets.h"
#include "kit_display.h"

static int checks, failures;

#define CHECK(cond, ...) \
    do { \
        checks++; \
        if (!(cond)) { \
            failures++; \
            printf("FAIL %s:%d: ", __FILE__, __LINE__); \
            printf(__VA_ARGS__); \
            printf("\n"); \
        } \
    } while (0)

int main(int argc, char **argv)
{
    if (argc < 2 || kit_open(argv[1]) != 0) {
        printf("usage: kit_reach_test ROM\n");
        return 2;
    }
    /* UI textures by pc.idx bucket and sub-entry: the 14 weather textures
     * (map/background/Weather_%02d_dst.bin, Scene3D_ExecuteEnvironmentCommand.c:106)
     * and a fifteenth with no stream that loads it, com_key in de, es and
     * fr, the staff roll's unused page 53, and two with no name found */
    static const int tex[][2] = {
        {724, 1}, {437, 1}, {150, 1}, {887, -1}, {795, 1}, {958, 3}, {97, 2}, {834, 0}, {129, 0}, {487, -1}, {877, 0},
        {590, 2}, {303, -1}, {16, -1}, {600, -1}, {650, 2}, {1021, 2}, {801, 1}, {598, 3}, {91, 3}, {661, -1},
    };
    for (unsigned int i = 0; i < sizeof tex / sizeof tex[0]; i++) {
        int t = kit_texture_at(tex[i][0], tex[i][1]);
        UiImage img;
        KitTextureInfo info;
        CHECK(t >= 0 && kit_texture_info(t, &info) == 0 && info.w > 0 && info.h > 0 && kit_texture_image(t, 0, &img) == 0 &&
              img.w == info.w && img.h == info.h, "texture at %d.%d", tex[i][0], tex[i][1]);
    }
    CHECK(kit_texture_at(724, 7) == -1 && kit_texture_at(-1, -1) == -1, "no texture at a bucket that has none");
    /* display files no code names: every language's Title_Engage and
     * Title_Free, and Law_Ihan without a language folder */
    static const char *const langs[] = {"us", "de", "es", "fr"};
    static const char *const names[] = {"Title_Engage", "Title_Free"};
    for (int n = 0; n < 2; n++)
        for (int l = 0; l < 4; l++) {
            char obn_path[64], ebn_path[64];
            const KitObn *obn = NULL;
            const KitEbn *ebn = NULL;
            snprintf(obn_path, sizeof obn_path, "battle/bt_title/%s/%s.obn", langs[l], names[n]);
            snprintf(ebn_path, sizeof ebn_path, "battle/bt_title/%s/%s.ebn", langs[l], names[n]);
            CHECK(kit_obn_open(obn_path, &obn) == 0 && obn, "%s", obn_path);
            CHECK(obn && kit_ebn_open(ebn_path, obn, &ebn) == 0 && ebn, "%s", ebn_path);
        }
    const KitObn *obn = NULL;
    const KitEbn *ebn = NULL;
    CHECK(kit_obn_open("battle/low/laweff/Law_Ihan.obn", &obn) == 0 && obn, "Law_Ihan.obn without a language");
    CHECK(obn && kit_ebn_open("battle/low/laweff/Law_Ihan.ebn", obn, &ebn) == 0 && ebn, "Law_Ihan.ebn without a language");
    CHECK(kit_obn_open("battle/bt_title/us/Title_None.obn", &obn) != 0, "a display file that does not exist fails");
    printf("kit_reach_test: %d checks, %d failures\n", checks, failures);
    return failures != 0;
}
