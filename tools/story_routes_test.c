#include "../mods/story_routes.h"
#include "../mods/characters.h"

#include <stdio.h>

#define CHECK(expr) do { if (!(expr)) { \
    fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #expr); return 1; \
} } while (0)

int main(void)
{
    uint8_t value = 0;
    Dd2StoryRoute route = dd2_story_stock;
    CHECK(dd2_story_valid(&route));
    const Dd2StoryProfile *abobo = dd2_story_for_character(DD2_CHARACTER_ABOBO);
    CHECK(abobo->intro == DD2_STORY_INTRO_ABOBO);
    CHECK(abobo->route == &dd2_story_stock);
    CHECK(abobo->difficulty == DD2_STORY_DIFFICULTY_UNLOCK_ALL);
    CHECK(abobo->save_key && dd2_story_profile_by_key(abobo->save_key) == abobo);
    for (unsigned id = 0; id < 256; ++id) {
        if (id == DD2_CHARACTER_ABOBO) continue;
        CHECK(dd2_story_for_character((uint8_t)id) ==
              (id >= DD2_CHARACTER_LINDA && id < DD2_CHARACTER_COUNT ?
               &dd2_story_all_paths_profile : &dd2_story_standard_profile));
    }
    CHECK(dd2_story_standard_profile.route == dd2_story_all_paths_profile.route);
    CHECK(dd2_story_all_paths_profile.difficulty == DD2_STORY_DIFFICULTY_UNLOCK_ALL);
    for (unsigned area = 0; area < DD2_STORY_AREAS; ++area) {
        CHECK(dd2_story_next_area(&route, (uint8_t)area, &value));
        CHECK(value == area + 1);
        CHECK(dd2_story_scene(&route, (uint8_t)area, &value));
        CHECK(value == DD2_SCENE_NATIVE);
    }
    route.missions[1] = 3; route.missions[2] = 2;
    route.scenes[2] = 1; route.scenes[3] = DD2_SCENE_NONE; route.scenes[4] = 2;
    CHECK(dd2_story_valid(&route));
    CHECK(dd2_story_next_area(&route, 0, &value) && value == 2);
    CHECK(dd2_story_next_area(&route, 2, &value) && value == 1);
    CHECK(dd2_story_next_area(&route, 1, &value) && value == 3);
    CHECK(dd2_story_next_area(&route, 3, &value) && value == 4);
    CHECK(dd2_story_next_area(&route, 4, &value) && value == 5);
    CHECK(dd2_story_next_area(&route, 14, &value) && value == DD2_STORY_END);
    CHECK(dd2_story_scene(&route, 2, &value) && value == 1);
    CHECK(dd2_story_scene(&route, 3, &value) && value == DD2_SCENE_NONE);
    CHECK(dd2_story_scene(&route, 4, &value) && value == 2);
    /* A moved multi-area mission keeps its areas together. */
    route.missions[2] = 4; route.missions[3] = 2;
    CHECK(dd2_story_valid(&route));
    CHECK(dd2_story_next_area(&route, 2, &value) && value == 3);
    CHECK(dd2_story_next_area(&route, 3, &value) && value == 4);
    CHECK(dd2_story_next_area(&route, 4, &value) && value == 1);
    CHECK(dd2_story_next_area(&route, 1, &value) && value == 5);
    CHECK(dd2_story_difficulty_end(&route, 0, &value) && value == 4);
    CHECK(dd2_story_difficulty_end(&route, 1, &value) && value == 12);
    CHECK(dd2_story_difficulty_end(&route, 2, &value) && value == DD2_STORY_END);
    CHECK(!dd2_story_difficulty_end(&route, 3, &value));
    CHECK(!dd2_story_difficulty_end(NULL, 0, &value));
    CHECK(!dd2_story_next_area(&route, 15, &value));
    CHECK(!dd2_story_next_area(&route, 0, NULL));
    CHECK(!dd2_story_scene(NULL, 0, &value));
    route.missions[2] = 3;
    CHECK(!dd2_story_valid(&route));
    route = dd2_story_stock; route.missions[0] = 2;
    CHECK(!dd2_story_valid(&route));
    route = dd2_story_stock; route.missions[8] = 8;
    CHECK(!dd2_story_valid(&route));
    route = dd2_story_stock; route.scenes[1] = 4;
    CHECK(!dd2_story_valid(&route));
    route = dd2_story_stock; route.scenes[0] = DD2_SCENE_NONE;
    CHECK(!dd2_story_valid(&route));
    Dd2StoryCard cards[DD2_STORY_END + 1] = {{ "Field notes", { "Keep watch." }, 180 }};
    Dd2StoryProfile profile = { &dd2_story_stock, DD2_STORY_DIFFICULTY_ROUTE, 7, cards, DD2_STORY_INTRO_NATIVE };
    CHECK(dd2_story_card_for_area(&profile, 0) == cards);
    CHECK(!dd2_story_card_for_area(&profile, 1));
    CHECK(!dd2_story_card_for_area(&profile, 16));
    CHECK(!dd2_story_card_for_area(&dd2_story_standard_profile, 0));
    cards[0].frames = 241;
    CHECK(!dd2_story_card_for_area(&profile, 0));
    cards[0].frames = 180;
    cards[0].lines[1] = "A caption line longer than the allowed width";
    CHECK(!dd2_story_card_for_area(&profile, 0));
    cards[0].lines[1] = "No control characters\t";
    CHECK(!dd2_story_card_for_area(&profile, 0));
    cards[0].lines[1] = "\xC2\xA1" "Cuidado, ni" "\xC3\xB1" "a!";
    CHECK(dd2_story_card_for_area(&profile, 0) == cards);
    cards[0].lines[1] = "Broken \xC3";
    CHECK(!dd2_story_card_for_area(&profile, 0));
    CHECK(!dd2_story_profile_by_key(7));
    puts("PASS story routes, scene choices, captions and invalid profiles");
    return 0;
}
