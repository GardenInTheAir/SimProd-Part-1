#ifndef SCENARIO_H
#define SCENARIO_H

// Type
// ----

struct Scenario {
  // The reference timeline
  struct Timeline* timeline;
};

// Creation
// --------

/**
 * Creates a scenario
 *
 * @param timeline  The reference timeline
 * @return          The resulting scenario
 */
struct Scenario* scenario_create(const struct Timeline* timeline);

// Destruction
// -----------

/**
 * Deletes a scenario
 *
 * @param scenario  The scenario to delete
 */
void scenario_delete(struct Scenario** scenario);

// Accessors
// ---------

/**
 * Prints a scenario to stdout
 *
 * @param scenario  The scenario to print
 */
void scenario_print(const struct Scenario* scenario);

#endif
