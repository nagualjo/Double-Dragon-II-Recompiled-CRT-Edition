#include "dd2_story_intro.h"
#include "../mods/story_runtime.h"
#include "cyc_mod.h"
#include "cyc_render.h"
#include "dd2_intro_png.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define STB_IMAGE_STATIC
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#include "stb_image.h"

enum {
    WIDTH = 256, HEIGHT = 240, PIXELS = WIDTH * HEIGHT,
    NATIVE_INDEX = 0xFC,
    OPENING_X = 24, OPENING_Y = 168, OPENING_COLUMNS = 22,
    TEXT_X = 48, TEXT_Y = 156, TEXT_STEP = 16, TITLE_Y = 220, SAFE_X = 8,
    FONT_COLOR = 0x22
};

typedef struct {
    const unsigned char *png;
    int size;
    const char *lines[5];
    const char *title;
} IntroPanel;

static const IntroPanel panels[] = {
    {intro_png_0, sizeof intro_png_0,
        {"THE SHADOW WARRIORS,", "THE TOP CRIME GANG,", "KIDNAPPED MARIAN,",
         "BILLY'S GIRLFRIEND,", "TO LURE HIM INTO A TRAP."}},
    {intro_png_1, sizeof intro_png_1,
        {"WHEN ABOBO HEARD", "THE NEWS, HIS HEART", "ALMOST STOPPED.", "", "MARIAN?!"}},
    {intro_png_2, sizeof intro_png_2,
        {"MONTHS AGO, MARIAN", "HAD FOUND ABOBO", "WOUNDED IN AN ALLEY.", "", "SHE HAD HELPED HIM."}},
    {intro_png_3, sizeof intro_png_3,
        {"TO MARIAN, IT WAS", "AN ACT OF KINDNESS.", "", "TO ABOBO...", "IT WAS TRUE LOVE."}},
    {intro_png_4, sizeof intro_png_4,
        {"ABOBO WOULD ASK", "HIS BOSS TO FREE HER.", "", "HE WAS SURE", "HE WOULD UNDERSTAND."}},
    {intro_png_5, sizeof intro_png_5,
        {"THE WAREHOUSE WAS EMPTY.", "NO SIGN OF MARIAN.", "ABOBO HAD ASKED NICELY.",
         "NOW HIS FISTS WILL DO THE TALKING."}, "MISION 1 - LOVE HURTS"},
};

/* Keep slot 0 and its timer in the native sequence. Reuse its glyph banks on the
 * six illustrated slots, ending on the custom Mission 1 scene.
 * Offsets and expected bytes are for USA Rev 1. */
static const struct {
    uint32_t offset;
    uint8_t original, replacement;
} changes[] = {
    {0x1FBA8, 0x3E, 0x3D}, {0x1FBA9, 0x3F, 0x3D}, {0x1FBAA, 0x40, 0x3D},
    {0x1FBAB, 0x4B, 0x3D}, {0x1FBAC, 0x4C, 0x3D}, {0x1FBAD, 0x4D, 0x3D},
    {0x1FBAE, 0x49, 0xFF},
    {0x1FBB2, 120, 150}, {0x1FBB3, 160, 135}, {0x1FBB4, 120, 160},
    {0x1FBB5, 40, 150}, {0x1FBB6, 20, 150}, {0x1FBB7, 20, 160},
};

static uint32_t pictures[sizeof panels / sizeof panels[0]][PIXELS];
static uint32_t composed[PIXELS];
static bool cache_tried, ready, active, attempted;
static unsigned installed;

static uint8_t tile_for(char letter)
{
    if (letter >= 'A' && letter <= 'Z') return (uint8_t)(0xD0 + letter - 'A');
    if (letter >= '0' && letter <= '9') return (uint8_t)(0xEA + letter - '0');
    switch (letter) {
    case '-': return 0xF4;
    case '.': return 0xF6;
    case ',':
    case '\'': return 0xF7;
    case '!': return 0xFA;
    case '?': return 0xFC;
    default: return 0;
    }
}

static bool load_pictures(void)
{
    if (cache_tried) return ready;
    cache_tried = true;
    for (unsigned i = 0; i < sizeof panels / sizeof panels[0]; ++i) {
        int width, height, channels;
        const IntroPanel *panel = &panels[i];
        if (!stbi_info_from_memory(panel->png, panel->size, &width, &height, &channels) ||
            width != WIDTH || height != HEIGHT) return false;
        unsigned char *rgb = stbi_load_from_memory(panel->png, panel->size,
                                                   &width, &height, &channels, 3);
        if (!rgb) return false;
        for (unsigned p = 0; p < PIXELS; ++p) {
            const unsigned char *c = rgb + 3 * p;
            pictures[i][p] = 0xFF000000u | (uint32_t)c[0] << 16 | (uint32_t)c[1] << 8 | c[2];
        }
        stbi_image_free(rgb);
    }
    ready = true;
    return true;
}

static void remove_changes(void)
{
    while (installed) cyc_mod_remove_prg_read_override(changes[--installed].offset);
    active = false;
}

static bool apply_changes(void)
{
    /* Another runtime mod may already supply one of these reads. */
    for (unsigned i = 0; i < cyc_mod_rom_read_override_count(); ++i) {
        const CycModReadOverride *entry = &cyc_mod_rom_read_overrides[i];
        for (unsigned j = 0; j < sizeof changes / sizeof changes[0]; ++j)
            if (entry->qualified ? entry->prg_offset == changes[j].offset :
                entry->addr == (uint16_t)(changes[j].offset - 0x10000u))
                return false;
    }
    for (; installed < sizeof changes / sizeof changes[0]; ++installed) {
        if (!cyc_mod_set_prg_read_override(changes[installed].offset,
                                          changes[installed].original,
                                          changes[installed].replacement)) {
            remove_changes();
            return false;
        }
    }
    return true;
}

void dd2_story_sync_intro(void)
{
    if (dd2_story_active_intro() != DD2_STORY_INTRO_ABOBO) {
        remove_changes();
        attempted = false;
        return;
    }
    if (attempted) return;
    attempted = true;
    active = load_pictures() && apply_changes();
    if (!active) fprintf(stderr, "[DD2] Abobo intro unavailable; using the native prologue.\n");
}

void dd2_story_restore_intro(void)
{
    remove_changes();
    attempted = false;
    dd2_story_sync_intro();
}

static unsigned glyph_advance(char letter, bool compact)
{
    if (compact) {
        if (letter == ' ') return 3;
        if (letter == '.') return 4;
        if (letter == 'I') return 6;
    }
    return 8;
}

static void draw_native_line(const char *text, unsigned x, unsigned y,
                             uint16_t table, uint32_t ink, bool compact)
{
    for (; *text && x + 8 <= WIDTH; ++text) {
        const uint8_t tile = tile_for(*text);
        uint32_t *out = composed + y * WIDTH + x;
        x += glyph_advance(*text, compact);
        if (!tile) continue;
        const uint16_t pattern = (uint16_t)(table + tile * 16);
        /* Raise the cartridge's comma to the top of the apostrophe cell. */
        const unsigned rise = *text == '\'' ? 3 : 0;
        for (unsigned row = 0; row + rise < 8; ++row) {
            const uint16_t scan = (uint16_t)(pattern + row + rise);
            const uint8_t bits = cyc_render_chr(scan) | cyc_render_chr((uint16_t)(scan + 8));
            for (unsigned col = 0; col < 8; ++col)
                if (bits & (0x80u >> col)) out[row * WIDTH + col] = ink;
        }
    }
}

static void draw_centered_line(const char *text, unsigned y, uint16_t table, uint32_t ink)
{
    size_t width = strlen(text) * 8;
    const bool compact = width > WIDTH - 2 * SAFE_X;
    if (compact) {
        width = 0;
        for (const char *letter = text; *letter; ++letter)
            width += glyph_advance(*letter, true);
    }
    if (width <= WIDTH - 2 * SAFE_X)
        draw_native_line(text, (unsigned)(WIDTH - width) / 2, y, table, ink, compact);
}

static void draw_native_caption(const IntroPanel *panel)
{
    /* Both captions and the opening use the loaded cartridge's tile font. */
    const uint16_t table = cyc_render_line_bg_table(40);
    const uint32_t ink = cyc_render_color_value(FONT_COLOR);
    for (unsigned row = 0; row < sizeof panel->lines / sizeof panel->lines[0]; ++row) {
        const char *line = panel->lines[row];
        if (!line) continue;
        const unsigned y = TEXT_Y + row * TEXT_STEP;
        if (panel->title)
            draw_centered_line(line, y, table, ink);
        else
            draw_native_line(line, TEXT_X, y, table, ink, false);
    }
    if (panel->title) draw_centered_line(panel->title, TITLE_Y, table, ink);
}

static const uint32_t *opening_picture(const uint32_t *native)
{
    static const char *const lines[] = { "BILLY AND JIMMY LEE...", "THE DOUBLE DRAGONS !" };

    /* The first row of the original W is empty. Its next row starts with
     * an ink pixel. Sample both so the replacement follows the native fade. */
    const uint32_t background = native[OPENING_Y * WIDTH + OPENING_X];
    const uint32_t ink = native[(OPENING_Y + 1) * WIDTH + OPENING_X];
    if (ink == background || !(cyc_render_line_mask(OPENING_Y) & 0x08)) return NULL;

    memcpy(composed, native, sizeof composed);
    const uint16_t table = cyc_render_line_bg_table(OPENING_Y);
    for (unsigned line = 0; line < sizeof lines / sizeof lines[0]; ++line) {
        const unsigned y = OPENING_Y + line * TEXT_STEP;
        for (unsigned row = y; row < y + 8; ++row)
            for (unsigned col = OPENING_X; col < OPENING_X + OPENING_COLUMNS * 8; ++col)
                composed[row * WIDTH + col] = background;
        draw_native_line(lines[line], OPENING_X, y, table, ink, false);
    }
    return composed;
}

const uint32_t *dd2_story_intro_picture(const uint32_t *native)
{
    if (!active || dd2_story_active_intro() != DD2_STORY_INTRO_ABOBO) return NULL;
    const unsigned index = cyc_mod_peek(NATIVE_INDEX);
    if (!index) return opening_picture(native);
    if (index > sizeof panels / sizeof panels[0]) return NULL;
    const unsigned slide = index - 1;
    memcpy(composed, pictures[slide], sizeof composed);
    if (cyc_render_line_mask(40) & 0x08) draw_native_caption(&panels[slide]);
    return composed;
}

const uint32_t *dd2_story_transition_picture(void)
{
    typedef struct {
        const unsigned char *png;
        int size;
        unsigned until;
    } TransitionPanel;
    static const TransitionPanel scenes[][4] = {
        [DD2_STORY_CARD_LOVE_TAKES_FLIGHT] = {
            {love_takes_flight_0, sizeof love_takes_flight_0, 45},
            {love_takes_flight_1, sizeof love_takes_flight_1, 107},
            {love_takes_flight_2, sizeof love_takes_flight_2, 151},
            {love_takes_flight_3, sizeof love_takes_flight_3, 184},
        },
        [DD2_STORY_CARD_LOVE_IS_IN_THE_AIR] = {
            {love_is_in_the_air_0, sizeof love_is_in_the_air_0, 53},
            {love_is_in_the_air_1, sizeof love_is_in_the_air_1, 98},
            {love_is_in_the_air_2, sizeof love_is_in_the_air_2, 154},
            {love_is_in_the_air_3, sizeof love_is_in_the_air_3, 192},
        },
    };
    static uint32_t picture[PIXELS];
    static const TransitionPanel *cached;
    const Dd2StoryCard *card = dd2_story_active_card();
    if (!card || card->scene == DD2_STORY_CARD_OVERLAY ||
        (unsigned)card->scene >= sizeof scenes / sizeof scenes[0]) return NULL;

    const unsigned elapsed = dd2_story_card_elapsed(card);
    for (unsigned i = 0; i < sizeof scenes[0] / sizeof scenes[0][0]; ++i) {
        const TransitionPanel *panel = &scenes[card->scene][i];
        if (elapsed < panel->until) {
            if (panel == cached) return picture;
            int width, height, channels;
            unsigned char *rgb = stbi_load_from_memory(panel->png, panel->size,
                                                       &width, &height, &channels, 3);
            if (!rgb || width != WIDTH || height != HEIGHT) {
                stbi_image_free(rgb);
                return NULL;
            }
            for (unsigned pixel = 0; pixel < PIXELS; ++pixel)
                picture[pixel] = 0xFF000000u | (uint32_t)rgb[pixel * 3] << 16 |
                                 (uint32_t)rgb[pixel * 3 + 1] << 8 | rgb[pixel * 3 + 2];
            stbi_image_free(rgb);
            cached = panel;
            return picture;
        }
    }
    return NULL;
}
