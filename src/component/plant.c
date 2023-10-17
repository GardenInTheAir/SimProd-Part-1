#include "plant.h"

#include <stdlib.h>
#include <string.h>

// Initialization
// --------------

void plant_initialize(struct Plant* plant,
                      const char* id,
                      const struct Timeline* timeline,
                      const struct Zone* zone,
                      const mw* powers) {
  strncpy(plant->id, id, ID_MAX_LENGTH);
  plant->timeline = timeline;
  plant->zone = zone;
  plant->powers = malloc(timeline->num_future_timesteps * sizeof(mw));
  memcpy(plant->powers, powers, timeline->num_future_timesteps * sizeof(mw));
}

// Destruction
// -----------

void plant_free(struct Plant* plant) {
  free(plant->powers);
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
  for (int t = 0; t < plant1->timeline->num_future_timesteps; ++t)
    if (plant1->powers[t] != plant2->powers[t])
      return false;
  return true;
}

// JSON serialization
// ------------------

json_t* plant_to_json(const struct Plant* plant) {
  json_t* jpowers = json_array();
  for (int t = 0; t < plant->timeline->num_future_timesteps; ++t)
    json_array_append_new(jpowers, json_integer(plant->powers[t]));
  return json_pack("{s:s,s:s,s:o}",
                   "id", plant->id,
                   "zone", plant->zone->id,
                   "powers", jpowers);
}
