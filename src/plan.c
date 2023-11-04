#include "plan.h"

// Initialization
// --------------

void plan_initialize(struct Plan* plan,
                     const struct Timeline* timeline) {
  timeline_copy(&plan->timeline, timeline);
  plan->productions =
    malloc(timeline->num_future_timesteps * sizeof(struct Treemap));
  for (int t = 0; t < timeline->num_future_timesteps; ++t)
    treemap_initialize(plan->productions + t);
}

// Destruction
// -----------

void plan_free(struct Plan* plan) {
  for (int t = 0; t < plan->timeline.num_future_timesteps; ++t)
    treemap_delete(plan->productions + t);
  free(plan->productions);
  timeline_free(&plan->timeline);
}

// Modifiers
// ---------

void plan_set_production(struct Plan* plan,
                         int t,
                         const char* id,
                         mw production) {
  treemap_set(plan->productions + t, id, production);
}

// Accessors
// ---------

mw plan_get_production(struct Plan* plan,
                       int t,
                       const char* id,
                       mw production) {
  return treemap_get(plan->productions + t, id);
}

// JSON serialization
// ------------------

json_t* plan_to_json(const struct Plan* plan) {
  return json_pack("{s:o,s:[]}",
                   "timeline",
                   timeline_to_json(&plan->timeline),
                   "productions");
}
