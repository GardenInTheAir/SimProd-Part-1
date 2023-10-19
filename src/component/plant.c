#include "plant.h"

#include <stdlib.h>
#include <string.h>

// Initialization
// --------------

void plant_initialize(struct Plant* plant,
                      const char* id,
                      const struct Timeline* timeline,
                      const struct Zone* zone,
                      const mw* min_powers,
                      const mw* max_powers) {
  strncpy(plant->id, id, ID_MAX_LENGTH);
  plant->timeline = timeline;
  plant->zone = zone;
  plant->min_powers = malloc(timeline->num_future_timesteps * sizeof(mw));
  plant->max_powers = malloc(timeline->num_future_timesteps * sizeof(mw));
  memcpy(plant->min_powers, min_powers,
         timeline->num_future_timesteps * sizeof(mw));
  memcpy(plant->max_powers, max_powers,
         timeline->num_future_timesteps * sizeof(mw));
}

// Destruction
// -----------

void plant_free(struct Plant* plant) {
  free(plant->min_powers);
  free(plant->max_powers);
}

// Accessors
// ---------

bool plant_are_equal(const struct Plant* plant1, const struct Plant* plant2) {
  if (strcmp(plant1->id, plant2->id) != 0)
    return false;
  if (!timeline_are_equal(plant1->timeline, plant2->timeline))
    return false;
  if (!zone_are_equal(plant1->zone, plant2->zone))
    return false;
  for (int t = 0; t < plant1->timeline->num_future_timesteps; ++t) {
    if (plant1->min_powers[t] != plant2->min_powers[t])
      return false;
    if (plant1->max_powers[t] != plant2->max_powers[t])
      return false;
  }
  return true;
}

// JSON serialization
// ------------------

json_t* plant_to_json(const struct Plant* plant) {
  json_t* j_min_powers = json_array();
  json_t* j_max_powers = json_array();
  for (int t = 0; t < plant->timeline->num_future_timesteps; ++t) {
    json_array_append_new(j_min_powers, json_real(plant->min_powers[t]));
    json_array_append_new(j_max_powers, json_real(plant->max_powers[t]));
  }
  return json_pack("{s:s,s:s,s:o,s:o}",
                   "id", plant->id,
                   "zone", plant->zone->id,
                   "min-powers", j_min_powers,
                   "max-powers", j_max_powers);
}
