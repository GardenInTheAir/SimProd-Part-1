#ifndef ZONE_H
#define ZONE_H

#include "constants.h"
#include "unit.h"

// Type
// ----

struct Zone {
  // The identifier of the zone
  char id[ID_MAX_LENGTH + 1];
  // The reference timeline
  const struct Timeline* timeline;
  // The expected demand for each timestep
  mw* expected_demands;
};

// Initialization
// --------------

/**
 * Initializes a zone
 *
 * @param zone              The zone to initialize
 * @param id                The identifier of the zone
 * @param timeline          The reference timeline of the zone
 * @param expected_demands  The expected demand in the zone for each time step
 */
void zone_initialize(struct Zone* zone,
                     const char* id,
                     const struct Timeline* timeline,
                     const mw* expected_demands);

// Destruction
// -----------

/**
 * Frees a zone
 *
 * @param zone  The zone to free
 */
void zone_free(struct Zone* zone);

// Accessors
// ---------

/**
 * Prints a zone to stdout
 *
 * @param zone  The zone to print
 */
void zone_print(const struct Zone* zone);

#endif
