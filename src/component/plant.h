#ifndef PLANT_H
#define PLANT_H

#include "constants.h"
#include "timeline.h"
#include "unit.h"
#include "zone.h"

// Type
// ----

struct Plant {
  // The identifier of the plant
  char id[ID_MAX_LENGTH + 1];
  // The reference timeline
  const struct Timeline* timeline;
  // The zone in which the plant is located
  const struct Zone* zone;
  // The powers produced by the plant for each timestep
  mw* powers;
};

// Initialization
// --------------

/**
 * Initializes a plant
 *
 * @param plant     The plant to initialize
 * @param id        The identifier of the plant
 * @param timeline  The reference timeline of the plant
 * @param zone      The zone in which the plant is located
 * @param powers    The powers produced by the plant for each time step
 */
void plant_initialize(struct Plant* plant,
                      const char* id,
                      const struct Timeline* timeline,
                      const struct Zone* zone,
                      const mw* powers);

// Destruction
// -----------

/**
 * Frees a plant
 *
 * @param plant  The plant to free
 */
void plant_free(struct Plant* plant);

// Accessors
// ---------

/**
 * Indicates if two plants are equal
 *
 * @param plant1  The first plant
 * @param plant2  The second plant
 */
bool plant_are_equal(const struct Plant* plant1, const struct Plant* plant2);

// JSON serialization
// ------------------

/**
 * Converts a plant to a JSON value
 *
 * @param plant  The plant to convert
 * @return       The JSON value
 */
json_t* plant_to_json(const struct Plant* plant);

#endif
