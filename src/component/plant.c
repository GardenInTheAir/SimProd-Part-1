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
