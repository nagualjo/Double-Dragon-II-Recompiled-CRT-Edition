/* Optional story captions. The host presentation owns this layer. */
#include "dd2_story_card.h"
#include "../mods/story_runtime.h"
#include "cyc_chat_font.inc" /* public-domain 8x8 font supplied by the host */

static void fill(uint32_t *pixels, int pitch, int x, int y, int w, int h, uint32_t color)
{
    for (int row = y; row < y + h; ++row)
        for (int col = x; col < x + w; ++col)
            pixels[row * pitch + col] = color;
}

static void line(uint32_t *pixels, int pitch, int x, int y, int scale,
                 const char *text, uint32_t color)
{
    if (!text) return;
    unsigned letter;
    Dd2CardAccent accent;
    while (dd2_story_glyph(&text, &letter, &accent)) {
        const uint8_t *glyph = CHAT_FONT[letter - ' '];
        for (int row = 0; row < 8; ++row) {
            unsigned bits = glyph[row];
            if (accent == DD2_CARD_INVERT) bits = glyph[7 - row];
            else if (accent != DD2_CARD_PLAIN) {
                if (row == 0) bits = accent == DD2_CARD_ACUTE ? 0x10 :
                                     accent == DD2_CARD_TILDE ? 0x28 : 0x24;
                else bits = glyph[row - 1];
            }
            for (int col = 0; col < 8; ++col)
                if (bits & (1u << col))
                    fill(pixels, pitch, x + col * scale, y + row * scale,
                         scale, scale, color);
        }
        x += 8 * scale;
    }
}

static unsigned columns_of(const char *text)
{
    unsigned columns = 0, letter;
    Dd2CardAccent accent;
    if (text)
        while (dd2_story_glyph(&text, &letter, &accent)) ++columns;
    return columns;
}

void dd2_story_draw_card(uint32_t *pixels, int width, int height, int scale)
{
    const Dd2StoryCard *card = dd2_story_active_card();
    if (!card || card->scene != DD2_STORY_CARD_OVERLAY) return;
    unsigned columns = columns_of(card->title);
    for (unsigned i = 0; i < DD2_STORY_CARD_LINES; ++i) {
        unsigned length = columns_of(card->lines[i]);
        if (length > columns) columns = length;
    }
    const char hint[] = "Select: hide";
    if (columns < sizeof hint - 1) columns = sizeof hint - 1;
    int w = (8 * (int)columns + 16) * scale;
    int h = 66 * scale;
    int y = 7 * scale;
    if (w + 8 * scale > width || y + h > height) return;
    int x = (width - w) / 2;
    fill(pixels, width, x, y, w, h, 0xFF111828);
    fill(pixels, width, x, y, w, 2 * scale, 0xFFF9A746);
    x += 8 * scale;
    line(pixels, width, x, y + 8 * scale, scale, card->title, 0xFFFFCC86);
    for (unsigned i = 0; i < DD2_STORY_CARD_LINES; ++i)
        line(pixels, width, x, y + (22 + (int)i * 10) * scale,
             scale, card->lines[i], 0xFFF4F1E8);
    line(pixels, width, x, y + 52 * scale, scale, hint, 0xFFC3CDDE);
}
