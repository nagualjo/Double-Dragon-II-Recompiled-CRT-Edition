#pragma once

#include <stdbool.h>
#include <stdint.h>

enum {
    DD2_STORY_MISSIONS = 9,
    DD2_STORY_AREAS = 15,
    DD2_STORY_END = 0x0F,
    DD2_SCENE_NONE = 0xFE,
    DD2_SCENE_NATIVE = 0xFF
};

/* Missions are numbered 1–9. Each includes all of its internal areas.
 * A scene is a native area number, NONE, or NATIVE (the area's own scene). */
typedef struct {
    const char *id;
    uint8_t missions[DD2_STORY_MISSIONS];
    uint8_t scenes[DD2_STORY_AREAS];
} Dd2StoryRoute;

typedef enum {
    DD2_STORY_DIFFICULTY_ROUTE,
    DD2_STORY_DIFFICULTY_UNLOCK_ALL
} Dd2StoryDifficultyPolicy;

/* Difficulty policy belongs to the character profile. Multiple characters can
 * share the same story while using different progression rules. */
typedef struct {
    const Dd2StoryRoute *route;
    Dd2StoryDifficultyPolicy difficulty;
} Dd2StoryProfile;

extern const Dd2StoryRoute dd2_story_stock;
extern const Dd2StoryProfile dd2_story_standard_profile;
extern const Dd2StoryProfile dd2_story_all_paths_profile;

/* The selector supplies stable character IDs from the active save.
 * P1 owns the route. Either profile may unlock all missions. */
const Dd2StoryProfile *dd2_story_for_character(uint8_t character);

bool dd2_story_valid(const Dd2StoryRoute *route);
bool dd2_story_next_area(const Dd2StoryRoute *route, uint8_t area, uint8_t *next);
bool dd2_story_scene(const Dd2StoryRoute *route, uint8_t area, uint8_t *scene);
/* Easy and normal stop after missions 3 and 8 in route order. Hard reaches END. */
bool dd2_story_difficulty_end(const Dd2StoryRoute *route, uint8_t difficulty, uint8_t *area);
