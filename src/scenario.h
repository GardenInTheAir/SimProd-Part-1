#ifndef SCENARIO_H
#define SCENARIO_H

#include "component/zone.h"
#include "timeline.h"

// Constants
// ---------

#define MAX_NUM_ZONES 10

// Type
// ----

struct Scenario {
  // The reference timeline
  struct Timeline timeline;
  // The number of zones considered in the scenario
  unsigned int num_zones;
  // The zones considered in the scenario
  struct Zone zones[MAX_NUM_ZONES];
};

// Initialization
// --------------

/**
 * Initializes a scenario
 *
 * @param scenario  The scenario
 * @param timeline  The reference timeline
 */
void scenario_initialize(struct Scenario* scenario,
                         const struct Timeline* timeline);

// Destruction
// -----------

/**
 * Frees a scenario
 *
 * @param scenario  The scenario to delete
 */
void scenario_free(struct Scenario* scenario);

// Modifiers
// ---------

/**
 * Adds a zone to a scenario
 *
 * @param scenario  The scenario to which the zone is added
 * @param zone      The zone to add
 */
void scenario_add_zone(struct Scenario* scenario,
                       const struct Zone* zone);

// Accessors
// ---------

/**
 * Prints a scenario to stdout
 *
 * @param scenario  The scenario to print
 */
void scenario_print(const struct Scenario* scenario);

#endif
