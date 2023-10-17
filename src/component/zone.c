#include "zone.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "timeline.h"

// Creation
// --------

void zone_initialize(struct Zone* zone,
                     const char* id,
                     const struct Timeline* timeline,
                     const mw* expected_demands) {
  strncpy(zone->id, id, ID_MAX_LENGTH);
  zone->timeline = timeline;
  zone->expected_demands = malloc(timeline->num_future_timesteps * sizeof(mw));
  memcpy(zone->expected_demands,
         expected_demands,
         timeline->num_future_timesteps * sizeof(mw));
}

// Destruction
// -----------

void zone_free(struct Zone* zone) {
  free(zone->expected_demands);
}

// Accessors
// ---------

bool zone_are_equal(const struct Zone* zone1, const struct Zone* zone2) {
  if (strcmp(zone1->id, zone2->id) != 0)
    return false;
  if (!timeline_are_equal(zone1->timeline, zone2->timeline))
    return false;
  for (int t = 0; t < zone1->timeline->num_future_timesteps; ++t)
    if (zone1->expected_demands[t] != zone2->expected_demands[t])
      return false;
  return true;
}

void zone_print(const struct Zone* zone) {
  printf("A zone with identifier \"%s\"\n", zone->id);
  printf("  Expected demands: ");
  for (int t = 0; t < zone->timeline->num_future_timesteps; ++t) {
    if (t > 0) printf(", ");
    printf("%f", zone->expected_demands[t]);
  }
  printf("\n");
}

// JSON serialization
// ------------------

json_t* zone_to_json(const struct Zone* zone) {
  json_t* jdemands = json_array();
  for (int t = 0; t < zone->timeline->num_future_timesteps; ++t)
    json_array_append_new(jdemands, json_integer(zone->expected_demands[t]));
  return json_pack("{s:s,s:o}",
                   "id", zone->id,
                   "expected-demands", jdemands);
}
