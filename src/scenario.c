#include "scenario.h"

#include <stdio.h>
#include <stdlib.h>

#include "timeline.h"

// Creation
// --------

void scenario_initialize(struct Scenario* scenario,
                         const struct Timeline* timeline) {
  timeline_copy(&scenario->timeline, timeline);
  scenario->num_plants = 0;
  scenario->num_zones = 0;
}

// Destruction
// -----------

void scenario_free(struct Scenario* scenario) {
  timeline_free(&scenario->timeline);
}

// Modifiers
// ---------

void scenario_add_plant(struct Scenario* scenario,
                        const struct Plant* plant) {
  scenario->plants[scenario->num_plants++] = *plant;
}

void scenario_add_zone(struct Scenario* scenario,
                       const struct Zone* zone) {
  scenario->zones[scenario->num_zones++] = *zone;
}

// Accessors
// ---------

void scenario_print(const struct Scenario* scenario) {
  printf("A scenario with the following components:\n  ");
  timeline_print(&scenario->timeline);
  for (unsigned int z = 0; z < scenario->num_zones; ++z) {
    zone_print(scenario->zones + z);
  }
}

json_t* scenario_to_json(const struct Scenario* scenario) {
  return json_pack("{s:{},s:[],s:[]}", "timeline", "plants", "zones");
}
