#pragma once

#include "story_routes.h"

#include <stdbool.h>
#include <stdint.h>

/* Start is called after the selector has latched the two players. */
void dd2_story_start_new_game(void);
void dd2_story_enable_character_routes(void);
void dd2_character_story_start_enabled(bool on);

const Dd2StoryCard *dd2_story_active_card(void);
unsigned dd2_story_card_elapsed(const Dd2StoryCard *card);
void dd2_story_tick_card(void);
Dd2StoryIntro dd2_story_active_intro(void);
