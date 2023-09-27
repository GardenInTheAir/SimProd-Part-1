#ifndef ZONE_H
#define ZONE_H

#include "unit.h"

// Type
// ----

#define ID_MAX_LENGTH 20

struct Zone {
  // The identifier of the zone
  char id[ID_MAX_LENGTH + 1];
  // The reference timeline
  const struct Timeline* timeline;
  // The expected demand for each timestep
  mw* expected_demands;
};

// Creation
// --------

/**
 * Creates a zone
 *
 * @param id                The identifier of the zone
 * @param timeline          The reference timeline of the zone
 * @param expected_demands  The expected demand in the zone for each time step
 * @return                  The resulting zone
 */
struct Zone* zone_create(const char* id,
                         const struct Timeline* timeline,
                         const mw* expected_demands);

// Destruction
// -----------

/**
 * Deletes a zone
 *
 * @param zone  The zone to delete
 */
void zone_delete(struct Zone** zone);

// Accessors
// ---------

/**
 * Prints a zone to stdout
 *
 * @param zone  The zone to print
 */
void zone_print(const struct Zone* zone);

#endif
