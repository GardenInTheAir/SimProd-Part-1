#include "timeline.h"

#include <stdlib.h>

#include <tap.h>

#include "component/zone.h"
#include "component/plant.h"
#include "scenario.h"
#include "unit.h"

// Scenario equality
// =================

/**
 * Tests the scenario_are_equal function
 */
void test_scenario_are_equal(void) {
  diag("Testing scenario_are_equal");

  // Setup
  int durations[] = {10, 30, 60};
  struct Timeline timeline1, timeline2;
  timeline_initialize(&timeline1, 3, durations);
  timeline_initialize(&timeline2, 2, durations);
  mw expected_demands[] = {5.0, 6.0, 7.0};
  struct Zone zone1, zone2;
  zone_initialize(&zone1, "Z1", &timeline1, expected_demands);
  zone_initialize(&zone2, "Z2", &timeline1, expected_demands);
  mw min_powers[] = {1.0, 2.0, 3.0},
     max_powers[] = {7.0, 8.0, 9.0};
  struct Plant plant1, plant2;
  plant_initialize(&plant1, "P1", &timeline1, &zone1, min_powers, max_powers);
  plant_initialize(&plant2, "P2", &timeline1, &zone1, min_powers, max_powers);
  struct Scenario scenario1, scenario2, scenario3, scenario4, scenario5, scenario6;
  scenario_initialize(&scenario1, &timeline1);
  scenario_initialize(&scenario2, &timeline2);
  scenario_initialize(&scenario3, &timeline1);
  scenario_initialize(&scenario4, &timeline1);
  scenario_initialize(&scenario5, &timeline1);
  scenario_initialize(&scenario6, &timeline1);
  scenario_add_zone(&scenario3, &zone1);
  scenario_add_zone(&scenario4, &zone2);
  scenario_add_plant(&scenario5, &plant1);
  scenario_add_plant(&scenario6, &plant2);

  ok(scenario_are_equal(&scenario1, &scenario1),
     "an empty scenario is equal to itself");
  ok(!scenario_are_equal(&scenario1, &scenario2),
     "scenario with different timelines are different");
  ok(!scenario_are_equal(&scenario1, &scenario3),
     "an empty scenario is different from a scenario with one zone");
  ok(!scenario_are_equal(&scenario3, &scenario4),
     "two scenarios with different zones are different");
  ok(!scenario_are_equal(&scenario1, &scenario5),
     "an empty scenario is different from a scenario with one plant");
  ok(!scenario_are_equal(&scenario5, &scenario6),
     "two scenarios with different pants are different");

  // Teardown
  scenario_free(&scenario1);
  scenario_free(&scenario2);
  scenario_free(&scenario3);
  scenario_free(&scenario4);
  scenario_free(&scenario5);
  scenario_free(&scenario6);
  plant_free(&plant1);
  plant_free(&plant2);
  zone_free(&zone1);
  zone_free(&zone2);
  timeline_free(&timeline1);
  timeline_free(&timeline2);
}

// Empty scenario
// ==============

// An empty scenario with its timeline
struct EmptyScenario {
  struct Timeline timeline; // The timeline
  struct Scenario scenario; // The scenario
};

/**
 * Initializes an empty scenario with a timeline of 3 time steps
 *
 * @param empty_scenario  The empty scenario to initialize
 */
void empty_scenario_initialize(struct EmptyScenario* empty_scenario) {
  diag("Building an empty scenario");
  int durations[] = {10, 30, 60};
  timeline_initialize(&empty_scenario->timeline, 3, durations);
  scenario_initialize(&empty_scenario->scenario, &empty_scenario->timeline);
}

/**
 * Frees an empty scenario
 */
void empty_scenario_free(struct EmptyScenario* empty_scenario) {
  scenario_free(&empty_scenario->scenario);
  timeline_free(&empty_scenario->timeline);
}

/**
 * Tests the scenario_initialize function
 */
void test_empty_scenario_initialize(void) {
  diag("Testing scenario_initialize");
  struct EmptyScenario empty_scenario;
  empty_scenario_initialize(&empty_scenario);
  const struct Timeline* timeline = &empty_scenario.timeline;
  const struct Scenario* scenario = &empty_scenario.scenario;

  ok(timeline_are_equal(&scenario->timeline, timeline),
     "scenario timeline is equal to the provided timeline");
  cmp_ok(scenario->num_plants, "==", 0,
         "number of plants in scenario is 0");
  cmp_ok(scenario->num_zones, "==", 0,
         "number of zones in scenario is 0");

  empty_scenario_free(&empty_scenario);
}

/**
 * Tests the scenario_to_json function
 */
void test_empty_scenario_to_json(void) {
  diag("Testing scenario_to_json");
  struct EmptyScenario empty_scenario;
  empty_scenario_initialize(&empty_scenario);
  const struct Timeline* timeline = &empty_scenario.timeline;
  const struct Scenario* scenario = &empty_scenario.scenario;

  json_t* j = scenario_to_json(scenario);
  ok(json_is_object(j), "json value is an object");
  cmp_ok(json_object_size(j), "==", 3, "json object has size 3");
  const json_t* j_plants = json_object_get(j, "plants");
  const json_t* j_timeline = json_object_get(j, "timeline");
  const json_t* j_zones = json_object_get(j, "zones");
  ok(j_plants != NULL, "json value has key \"plants\"");
  ok(j_timeline != NULL, "json value has key \"timeline\"");
  ok(j_zones != NULL, "json value has key \"zones\"");
  ok(json_is_array(j_plants), "value associated with \"plants\" is array");
  cmp_ok(json_array_size(j_plants), "==", 0, "size of array \"plants\" is 0");
  json_t* j_source_timeline = timeline_to_json(timeline);
  ok(json_equal(j_timeline, j_source_timeline),
     "timeline and source timeline are equal as json values");
  json_decref(j_source_timeline);
  ok(json_is_array(j_zones), "value associated with \"zones\" is array");
  cmp_ok(json_array_size(j_zones), "==", 0, "size of array \"zones\" is 0");

  empty_scenario_free(&empty_scenario);
}

/**
 * Tests an empty scenario
 */
void test_empty_scenario(void) {
  test_empty_scenario_initialize();
  test_empty_scenario_to_json();
}

// Scenario with one zone
// ======================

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
 * Tests a scenario with one zone
 */
void test_one_zone_scenario(void) {
  test_scenario_add_zone();
}

// Scenario with one plant
// =======================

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
  mw min_powers[] = {1.0, 2.0, 3.0},
     max_powers[] = {7.0, 8.0, 9.0};
  struct Plant plant;
  plant_initialize(&plant, "P", &timeline, &zone, min_powers, max_powers);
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

/**
 * Tests a scenario with one zone and one plant
 */
void test_one_zone_and_one_plant_scenario(void) {
  test_scenario_add_plant();
}

// Main
// ====

int main(void) {
  test_scenario_are_equal();
  test_empty_scenario();
  test_one_zone_scenario();
  test_one_zone_and_one_plant_scenario();
  done_testing();
}
