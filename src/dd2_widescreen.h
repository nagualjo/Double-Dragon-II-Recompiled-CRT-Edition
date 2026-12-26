#pragma once

#include "dd2_world_view.h"

#include <stdbool.h>
#include <stdint.h>

bool dd2_widescreen_active(void);

/* The source is DD2's finished, already scaled and cropped stock picture.
 * The returned picture stays valid until the next composition or mod reset. */
const uint32_t *dd2_widescreen_compose(const uint32_t *pixels, int *width,
                                      int height, int scale, const Dd2WorldView *view,
                                      const uint32_t *background);
