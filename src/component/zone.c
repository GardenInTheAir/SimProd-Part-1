#include "zone.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "timeline.h"

// Creation
// --------

struct Zone* zone_create(const char* id,
                         const struct Timeline* timeline,
                         const mw* expected_demands) {
  struct Zone* zone = malloc(sizeof(struct Zone));
  strncpy(zone->id, id, ID_MAX_LENGTH);
  zone->timeline = timeline;
  zone->expected_demands = malloc(sizeof(mw));
  memcpy(zone->expected_demands,
         expected_demands,
         timeline->num_future_timesteps * sizeof(mw));
  return zone;
}

// Destruction
// -----------

void zone_delete(struct Zone** zone) {
  free((*zone)->expected_demands);
  free(*zone);
  *zone = NULL;
}

// Accessors
// ---------

void zone_print(const struct Zone* zone) {
  printf("A zone with identifier \"%s\"\n", zone->id);
  printf("  Expected demands: ");
  for (int t = 0; t < zone->timeline->num_future_timesteps; ++t) {
    if (t > 0) printf(", ");
    printf("%f", zone->expected_demands[t]);
  }
  printf("\n");
}
