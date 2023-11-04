#include "plan.h"

// Initialization
// --------------

void plan_initialize(struct Plan* plan,
                     const struct Scenario* scenario) {
  plan->scenario = scenario;
}

// Destruction
// -----------

void plan_free(struct Plan* plan) {
}

// JSON serialization
// ------------------

json_t* plan_to_json(const struct Plan* plan) {
  return json_pack("{s:o}", "scenario", scenario_to_json(plan->scenario));
}
