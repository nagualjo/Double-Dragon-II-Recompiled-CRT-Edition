#include "story_routes.h"

#include <stddef.h>

/* Keep multi-area missions intact. The first and last missions retain the
 * original opening and ending until custom cinematics are supported. */
static const uint8_t first_area[DD2_STORY_MISSIONS] = { 0, 1, 2, 3, 5, 6, 7, 12, 13 };
static const uint8_t last_area[DD2_STORY_MISSIONS] = { 0, 1, 2, 4, 5, 6, 11, 12, 14 };

const Dd2StoryRoute dd2_story_stock = {
    "stock", { 1, 2, 3, 4, 5, 6, 7, 8, 9 },
    { DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, DD2_SCENE_NATIVE,
      DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, DD2_SCENE_NATIVE,
      DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, DD2_SCENE_NATIVE,
      DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, DD2_SCENE_NATIVE,
      DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, DD2_SCENE_NATIVE }
};

const Dd2StoryProfile dd2_story_standard_profile = {
    &dd2_story_stock, DD2_STORY_DIFFICULTY_ROUTE, 0, NULL
};
const Dd2StoryProfile dd2_story_all_paths_profile = {
    &dd2_story_stock, DD2_STORY_DIFFICULTY_UNLOCK_ALL, 0, NULL
};

bool dd2_story_glyph(const char **text, unsigned *letter, Dd2CardAccent *accent)
{
    static const char latin[] = "AEIOUUNaeiouun";
    static const uint8_t tails[] = {
        0x81, 0x89, 0x8D, 0x93, 0x9A, 0x9C, 0x91,
        0xA1, 0xA9, 0xAD, 0xB3, 0xBA, 0xBC, 0xB1
    };
    const unsigned char *s = (const unsigned char *)*text;
    *accent = DD2_CARD_PLAIN;
    if (*s >= 32 && *s <= 126) {
        *letter = *s;
        ++*text;
        return true;
    }
    if (*s == 0xC2 && (s[1] == 0xA1 || s[1] == 0xBF)) {
        *letter = s[1] == 0xA1 ? '!' : '?';
        *accent = DD2_CARD_INVERT;
        *text += 2;
        return true;
    }
    if (*s != 0xC3) return false;
    for (unsigned i = 0; i < sizeof tails; ++i) {
        if (s[1] != tails[i]) continue;
        *letter = (unsigned char)latin[i];
        unsigned kind = i % 7;
        *accent = kind == 6 ? DD2_CARD_TILDE : kind == 5 ? DD2_CARD_DIAERESIS : DD2_CARD_ACUTE;
        *text += 2;
        return true;
    }
    return false;
}

static bool valid_card_line(const char *text)
{
    for (unsigned i = 0; *text; ++i) {
        unsigned letter;
        Dd2CardAccent accent;
        if (i >= DD2_STORY_CARD_COLUMNS || !dd2_story_glyph(&text, &letter, &accent)) return false;
    }
    return true;
}

const Dd2StoryCard *dd2_story_card_for_area(const Dd2StoryProfile *profile, uint8_t area)
{
    if (!profile || !profile->cards || area > DD2_STORY_END) return NULL;
    const Dd2StoryCard *card = &profile->cards[area];
    if (!card->title || !card->title[0] || !valid_card_line(card->title) ||
        !card->frames || card->frames > DD2_STORY_CARD_MAX_FRAMES)
        return NULL;
    for (unsigned i = 0; i < DD2_STORY_CARD_LINES; ++i)
        if (card->lines[i] && !valid_card_line(card->lines[i])) return NULL;
    return card;
}

/* Native scene lists exist only at these areas in USA Rev 1. */
static bool has_native_scene(uint8_t area)
{
    return area <= 3 || area == 5 || area == 6 || area == 7 ||
           area == 12 || area == 13 || area == 14;
}

bool dd2_story_valid(const Dd2StoryRoute *route)
{
    if (!route || !route->id || !route->id[0] ||
        route->missions[0] != 1 || route->missions[8] != 9) return false;
    unsigned seen = 0;
    for (unsigned i = 0; i < DD2_STORY_MISSIONS; ++i) {
        unsigned mission = route->missions[i];
        if (mission < 1 || mission > DD2_STORY_MISSIONS || (seen & (1u << mission)))
            return false;
        seen |= 1u << mission;
    }
    for (unsigned i = 0; i < DD2_STORY_AREAS; ++i) {
        uint8_t scene = route->scenes[i];
        if (scene != DD2_SCENE_NATIVE && scene != DD2_SCENE_NONE &&
            !has_native_scene(scene)) return false;
    }
    /* The opening and ending remain owned by the original game. */
    return route->scenes[0] == DD2_SCENE_NATIVE &&
           route->scenes[13] == DD2_SCENE_NATIVE &&
           route->scenes[14] == DD2_SCENE_NATIVE;
}

bool dd2_story_next_area(const Dd2StoryRoute *route, uint8_t area, uint8_t *next)
{
    if (!next || area >= DD2_STORY_AREAS || !dd2_story_valid(route)) return false;
    for (unsigned i = 0; i < DD2_STORY_MISSIONS; ++i) {
        unsigned mission = route->missions[i] - 1;
        if (area < first_area[mission] || area > last_area[mission]) continue;
        if (area < last_area[mission]) *next = area + 1;
        else if (i + 1 < DD2_STORY_MISSIONS) *next = first_area[route->missions[i + 1] - 1];
        else *next = DD2_STORY_END;
        return true;
    }
    return false;
}

bool dd2_story_scene(const Dd2StoryRoute *route, uint8_t area, uint8_t *scene)
{
    if (!scene || area >= DD2_STORY_AREAS || !dd2_story_valid(route)) return false;
    *scene = route->scenes[area];
    return true;
}

bool dd2_story_difficulty_end(const Dd2StoryRoute *route, uint8_t difficulty, uint8_t *area)
{
    if (!area || difficulty > 2 || !dd2_story_valid(route)) return false;
    if (difficulty == 2) *area = DD2_STORY_END;
    else {
        unsigned position = difficulty == 0 ? 2 : 7;
        *area = last_area[route->missions[position] - 1];
    }
    return true;
}
