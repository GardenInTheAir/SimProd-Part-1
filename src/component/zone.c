#include "zone.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "timeline.h"

// Initialization
// --------------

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

void zone_from_json(struct Zone* zone,
                    const struct Timeline* timeline,
                    json_t* j) {
  if (!json_is_object(j))
    fprintf(stderr, "JSON value is not an object\n");
  if (json_object_size(j) != 2)
    fprintf(stderr, "Size of JSON object is not 2\n");
  const json_t* j_id = json_object_get(j, JSON_ZONE_ID);
  if (j_id == NULL)
    fprintf(stderr, "Missing \"%s\" field\n", JSON_ZONE_ID);
  if (!json_is_string(j_id))
    fprintf(stderr, "The value associated with \"%s\" is not a string\n",
            JSON_ZONE_ID);
  const json_t* j_demands = json_object_get(j, JSON_ZONE_EXPECTED_DEMANDS);
  if (j_demands == NULL)
    fprintf(stderr, "Missing \"%s\" field\n", JSON_ZONE_EXPECTED_DEMANDS);
  if (!json_is_array(j_demands))
    fprintf(stderr, "The value associated with \"%s\" is not an array\n",
            JSON_ZONE_EXPECTED_DEMANDS);
  if (json_array_size(j_demands) != timeline->num_future_timesteps)
    fprintf(stderr, "The size of the array \"%s\" "
                    "is inconsistent with the timeline\n",
                    JSON_ZONE_EXPECTED_DEMANDS);
  mw expected_demands[timeline->num_future_timesteps];
  for (int t = 0; t < timeline->num_future_timesteps; ++t) {
    const json_t* j_demand = json_array_get(j_demands, t);
    if (!json_is_real(j_demand))
      fprintf(stderr, "The value at index %d of the array \"%s\" "
                      "is not a real value\n",
                      t,
                      JSON_ZONE_EXPECTED_DEMANDS);
    expected_demands[t] = json_real_value(j_demand);
  }
  zone_initialize(zone, json_string_value(j_id), timeline, expected_demands);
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
    json_array_append_new(jdemands, json_real(zone->expected_demands[t]));
  return json_pack("{s:s,s:o}",
                   JSON_ZONE_ID, zone->id,
                   JSON_ZONE_EXPECTED_DEMANDS, jdemands);
}
