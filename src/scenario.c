#include "scenario.h"

#include <stdio.h>
#include <stdlib.h>

#include "timeline.h"

// Creation
// --------

void scenario_initialize(struct Scenario* scenario,
                         const struct Timeline* timeline) {
  timeline_copy(scenario->timeline, timeline);
}

// Destruction
// -----------

void scenario_free(struct Scenario* scenario) {
  free(scenario->timeline);
}

// Accessors
// ---------

void scenario_print(const struct Scenario* scenario) {
  printf("A scenario with the following components:\n  ");
  timeline_print(scenario->timeline);
}
