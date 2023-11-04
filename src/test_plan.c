#include "plan.h"

#include <tap.h>

#include "scenario.h"

/**
 * Tests the plan_initialize function
 */
void test_plan_initialize(void) {
  diag("Testing plan_initialize");

  // Setup
  diag("Building a plan on an empty scenario");
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  struct Scenario scenario;
  scenario_initialize(&scenario, &timeline);
  struct Plan plan;
  plan_initialize(&plan, &scenario);

  // Checks
  ok(scenario_are_equal(plan.scenario, &scenario),
     "plan scenario is equal to the provided scenario");

  // Teardown
  plan_free(&plan);
  scenario_free(&scenario);
  timeline_free(&timeline);
}

/**
 * Tests the plan_to_json function
 */
void test_plan_to_json(void) {
  diag("Testing plan_to_json");

  diag("Building a plan on an empty scenario");
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  struct Scenario scenario;
  scenario_initialize(&scenario, &timeline);
  struct Plan plan;
  plan_initialize(&plan, &scenario);

  // Checks
  json_t* j = plan_to_json(&plan);
  ok(json_is_object(j), "json value is an object");
  cmp_ok(json_object_size(j), "==", 1, "json object has size 1");
  const json_t* j_scenario = json_object_get(j, "scenario");
  ok(j_scenario != NULL, "json value has key \"scenario\"");
  json_t* scenario_to_j = scenario_to_json(&scenario);
  ok(json_equal(j_scenario, scenario_to_j),
     "json value of scenario equals json scenaro value in plan");

  // Teardown
  json_decref(j);
  json_decref(scenario_to_j);
  plan_free(&plan);
  scenario_free(&scenario);
  timeline_free(&timeline);
}

int main(void) {
  test_plan_initialize();
  test_plan_to_json();
  done_testing();
}
