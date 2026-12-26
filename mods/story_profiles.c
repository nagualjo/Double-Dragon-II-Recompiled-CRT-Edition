#include "story_routes.h"
#include "characters.h"

#include <stddef.h>

static const Dd2StoryCard abobo_cards[DD2_STORY_AREAS + 1] = {
    [1] = {
        "LOVE TAKES FLIGHT",
        {NULL}, 184, DD2_STORY_CARD_LOVE_TAKES_FLIGHT
    },
    [2] = {
        "LOVE IS IN THE AIR",
        {NULL}, 192, DD2_STORY_CARD_LOVE_IS_IN_THE_AIR
    },
};

/* This scene extends the existing opening without changing the mission order. */
static const Dd2StoryProfile abobo = {
    &dd2_story_stock, DD2_STORY_DIFFICULTY_UNLOCK_ALL, 74, abobo_cards, DD2_STORY_INTRO_ABOBO
};
const Dd2StoryProfile *dd2_story_for_character(uint8_t character)
{
    if (character == DD2_CHARACTER_ABOBO) return &abobo;
    if (character >= DD2_CHARACTER_LINDA && character < DD2_CHARACTER_COUNT)
        return &dd2_story_all_paths_profile;
    return &dd2_story_standard_profile;
}

/* Retain older versions here when assigning a new preferred version. */
const Dd2StoryProfile *dd2_story_profile_by_key(uint8_t key)
{
    return key == abobo.save_key ? &abobo : NULL;
}
