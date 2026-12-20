/* Test-only profile. Never use this file for a release build. */
#include "../../mods/story_routes.h"

static const Dd2StoryRoute test_route = {
    "test-reordered", { 1, 3, 4, 2, 5, 6, 7, 8, 9 },
    { DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, 1, DD2_SCENE_NONE, 2,
      DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, DD2_SCENE_NATIVE,
      DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, DD2_SCENE_NATIVE,
      DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, DD2_SCENE_NATIVE }
};

static const Dd2StoryCard test_cards[DD2_STORY_END + 1] = {
    [0] = { "FIELD NOTES", { "Patrol the south road.", "Keep the radio clear." }, 180 },
    [2] = { "CHANGE OF PLAN", { "Meet at the far gate.", "The signal is a red lamp." }, 180 },
    [3] = { "PUNTO DE ENLACE", { "Deja una se" "\xC3\xB1" "al." }, 150 },
    [15] = { "DAYBREAK", { "The road is open." }, 210 }
};

static const Dd2StoryProfile test_profile = {
    &test_route, DD2_STORY_DIFFICULTY_UNLOCK_ALL, 73, test_cards, DD2_STORY_INTRO_NATIVE
};

const Dd2StoryProfile *dd2_story_for_character(uint8_t character)
{
    return character <= 1 ? &test_profile : &dd2_story_all_paths_profile;
}

const Dd2StoryProfile *dd2_story_profile_by_key(uint8_t key)
{
    return key == test_profile.save_key ? &test_profile : 0;
}
