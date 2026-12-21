#pragma once
#include <stdint.h>

/* The native prologue owns timing, music and input. */
void dd2_story_sync_intro(void);
void dd2_story_restore_intro(void);
const uint32_t *dd2_story_intro_picture(const uint32_t *native);
const uint32_t *dd2_story_transition_picture(void);
