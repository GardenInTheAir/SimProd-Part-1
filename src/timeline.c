#include "timeline.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Creation
// --------

void timeline_initialize(struct Timeline* timeline,
                         unsigned int num_future_timesteps,
                         const int* future_durations) {
  timeline->num_future_timesteps = num_future_timesteps;
  timeline->future_durations = malloc(num_future_timesteps * sizeof(int));
  memcpy(timeline->future_durations,
         future_durations,
         num_future_timesteps * sizeof(int));
}

void timeline_copy(struct Timeline* dest, const struct Timeline* src) {
  timeline_initialize(dest, src->num_future_timesteps, src->future_durations);
}

// Destruction
// -----------

void timeline_free(struct Timeline* timeline) {
  free(timeline->future_durations);
}

// Accessors
// ---------

bool timeline_are_equal(const struct Timeline* timeline1,
                        const struct Timeline* timeline2) {
  if (timeline1->num_future_timesteps != timeline2->num_future_timesteps)
    return false;
  for (int t = 0; t < timeline1->num_future_timesteps; ++t)
    if (timeline1->future_durations[t] != timeline2->future_durations[t])
      return false;
  return true;
}

void timeline_print(const struct Timeline* timeline) {
  printf("A timeline of %d future timesteps with durations ",
         timeline->num_future_timesteps);
  for (int t = 0; t < timeline->num_future_timesteps; ++t) {
    if (t > 0) printf(", ");
    printf("%dmin", timeline->future_durations[t]);
  }
  printf("\n");
}
