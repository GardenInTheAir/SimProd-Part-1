#include "timeline.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Creation
// --------

struct Timeline* timeline_create(unsigned int num_future_timesteps,
                                 const int* future_durations) {
  struct Timeline* timeline = malloc(sizeof(struct Timeline));
  timeline->num_future_timesteps = num_future_timesteps;
  timeline->future_durations = malloc(num_future_timesteps * sizeof(int));
  memcpy(timeline->future_durations,
         future_durations,
         num_future_timesteps * sizeof(int));
  return timeline;
}

struct Timeline* timeline_copy(const struct Timeline* timeline) {
  return timeline_create(timeline->num_future_timesteps,
                         timeline->future_durations);
}

// Destruction
// -----------

void timeline_delete(struct Timeline** timeline) {
  free((*timeline)->future_durations);
  free(*timeline);
  *timeline = NULL;
}

// Accessors
// ---------

void timeline_print(const struct Timeline* timeline) {
  printf("A timeline of %d future timesteps with durations ",
         timeline->num_future_timesteps);
  for (int t = 0; t < timeline->num_future_timesteps; ++t) {
    if (t > 0) printf(", ");
    printf("%dmin", timeline->future_durations[t]);
  }
  printf("\n");
}
