/* Test-only profile. Never use this file for a release build. */
#include "../../mods/story_routes.h"

static const Dd2StoryRoute test_route = {
    "test-reordered", { 1, 3, 4, 2, 5, 6, 7, 8, 9 },
    { DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, 1, DD2_SCENE_NONE, 2,
      DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, DD2_SCENE_NATIVE,
      DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, DD2_SCENE_NATIVE,
      DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, DD2_SCENE_NATIVE, DD2_SCENE_NATIVE }
};

static const Dd2StoryProfile test_profile = {
    &test_route, DD2_STORY_DIFFICULTY_UNLOCK_ALL
};

const Dd2StoryProfile *dd2_story_for_character(uint8_t character)
{
    return character == 0 ? &test_profile : &dd2_story_standard_profile;
}
