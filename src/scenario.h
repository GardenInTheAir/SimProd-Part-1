#ifndef SCENARIO_H
#define SCENARIO_H

// Type
// ----

struct Scenario {
  // The reference timeline
  struct Timeline* timeline;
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

// Accessors
// ---------

/**
 * Prints a scenario to stdout
 *
 * @param scenario  The scenario to print
 */
void scenario_print(const struct Scenario* scenario);

#endif
