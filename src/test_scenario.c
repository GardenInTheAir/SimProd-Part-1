#include "timeline.h"

#include <stdlib.h>

#include <tap.h>

#include "component/zone.h"
#include "component/plant.h"
#include "scenario.h"
#include "unit.h"

/**
 * Tests the scenario_initialize function
 */
void test_scenario_initialize(void) {
  diag("Testing scenario_initialize");

  // Setup
  diag("Building an empty scenario");
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  struct Scenario scenario;
  scenario_initialize(&scenario, &timeline);

  // Checks
  ok(timeline_are_equal(&scenario.timeline, &timeline),
     "scenario timeline is equal to the provided timeline");
  cmp_ok(scenario.num_plants, "==", 0,
         "number of plants in scenario is 0");
  cmp_ok(scenario.num_zones, "==", 0,
         "number of zones in scenario is 0");

  // Teardown
  scenario_free(&scenario);
  timeline_free(&timeline);
}

/**
 * Tests the scenario_add_zone function
 */
void test_scenario_add_zone(void) {
  diag("Testing scenario_add_zone");

  // Setup
  diag("Building a scenario with one zone");
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  mw expected_demands[] = {5.0, 6.0, 7.0};
  struct Zone zone;
  zone_initialize(&zone, "Z", &timeline, expected_demands);
  struct Scenario scenario;
  scenario_initialize(&scenario, &timeline);
  scenario_add_zone(&scenario, &zone);

  // Checks
  cmp_ok(scenario.num_zones, "==", 1,
         "number of zones in scenario is 1");
  ok(zone_are_equal(&scenario.zones[0], &zone),
     "first zone of scenario is equal to the provided zone");

  // Teardown
  scenario_free(&scenario);
  zone_free(&zone);
  timeline_free(&timeline);
}

/**
 * Tests the scenario_add_plant function
 */
void test_scenario_add_plant(void) {
  diag("Testing scenario_add_plant");

  // Setup
  diag("Building a scenario with one plant and one zone");
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  mw expected_demands[] = {5.0, 6.0, 7.0};
  struct Zone zone;
  zone_initialize(&zone, "Z", &timeline, expected_demands);
  mw powers[] = {1.0, 2.0, 3.0};
  struct Plant plant;
  plant_initialize(&plant, "P", &timeline, &zone, powers);
  struct Scenario scenario;
  scenario_initialize(&scenario, &timeline);
  scenario_add_zone(&scenario, &zone);
  scenario_add_plant(&scenario, &plant);

  // Checks
  cmp_ok(scenario.num_plants, "==", 1,
         "number of plants in scenario is 1");
  ok(plant_are_equal(&scenario.plants[0], &plant),
     "first scenario plant is equal to the provided plant");
  cmp_ok(scenario.num_zones, "==", 1,
         "number of zones in scenario is 1");
  ok(zone_are_equal(&scenario.zones[0], &zone),
     "first scenario zone is equal to the provided zone");

  // Teardown
  scenario_free(&scenario);
  plant_free(&plant);
  zone_free(&zone);
  timeline_free(&timeline);
}

int main(void) {
  test_scenario_initialize();
  test_scenario_add_zone();
  test_scenario_add_plant();
  done_testing();
}
