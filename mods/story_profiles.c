#include "story_routes.h"
#include "characters.h"

/* Assign a separate profile here when a character receives a new story. */
const Dd2StoryProfile *dd2_story_for_character(uint8_t character)
{
    if (character >= DD2_CHARACTER_LINDA && character < DD2_CHARACTER_COUNT)
        return &dd2_story_all_paths_profile;
    return &dd2_story_standard_profile;
}
