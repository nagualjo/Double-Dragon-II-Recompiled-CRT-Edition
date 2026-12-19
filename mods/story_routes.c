#include "story_routes.h"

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
    &dd2_story_stock, DD2_STORY_DIFFICULTY_ROUTE
};
const Dd2StoryProfile dd2_story_all_paths_profile = {
    &dd2_story_stock, DD2_STORY_DIFFICULTY_UNLOCK_ALL
};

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
