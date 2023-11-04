#ifndef PLAN_H
#define PLAN_H

#include <jansson.h>

#include "constants.h"
#include "scenario.h"

// Type
// ----

struct Plan {
  // The reference scenario
  const struct Scenario* scenario;
};

// Initialization
// --------------

/**
 * Initializes a plan
 *
 * @param plan      The plan to initialize
 * @param scenario  The reference scenario
 */
void plan_initialize(struct Plan* plan,
                     const struct Scenario* scenario);

// Destruction
// -----------

/**
 * Frees a plan
 *
 * @param plan  The plan to delete
 */
void plan_free(struct Plan* plan);

// JSON serialization
// ------------------

/**
 * Converts a plan to a JSON value
 *
 * @param plan  The plan to convert
 * @return      The JSON value
 */
json_t* plan_to_json(const struct Plan* plan);

#endif
