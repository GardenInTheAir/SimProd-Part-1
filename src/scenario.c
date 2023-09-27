#include "scenario.h"

#include <stdio.h>
#include <stdlib.h>

#include "timeline.h"

// Creation
// --------

struct Scenario* scenario_create(const struct Timeline* timeline) {
  struct Scenario* scenario = malloc(sizeof(struct Scenario));
  scenario->timeline = timeline_copy(timeline);
  return scenario;
}

// Destruction
// -----------

void scenario_delete(struct Scenario** scenario) {
  free((*scenario)->timeline);
  free(*scenario);
  *scenario = NULL;
}

// Accessors
// ---------

void scenario_print(const struct Scenario* scenario) {
  printf("A scenario with the following components:\n  ");
  timeline_print(scenario->timeline);
}
