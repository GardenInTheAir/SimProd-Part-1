#include "plan.h"

#include <tap.h>

#include "scenario.h"

// JSON verification helpers
// =========================

/**
 * Checks that the JSON shape of a JSON plan is as expected
 *
 * @param j_plan  The JSON value of a plan
 */
void test_plan_json_shape(const json_t* j_plan) {
  ok(json_is_object(j_plan), "json value is an object");
  cmp_ok(json_object_size(j_plan), "==", 2, "json object has size 2");
  const json_t* j_productions = json_object_get(j_plan, "productions");
  const json_t* j_timeline = json_object_get(j_plan, "timeline");
  ok(j_productions != NULL, "json value has key \"productions\"");
  ok(j_timeline != NULL, "json value has key \"timeline\"");
  ok(json_is_object(j_productions), "value associated with \"productions\" is object");
  ok(json_is_object(j_timeline), "value associated with \"timeline\" is object");
}

// Plan
// ====

/**
 * Tests the plan_initialize function
 */
void test_plan_initialize(void) {
  diag("Testing plan_initialize");

  // Setup
  diag("Building an empty plan");
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  struct Plan plan;
  plan_initialize(&plan, &timeline);

  // Checks
  ok(timeline_are_equal(&plan.timeline, &timeline),
     "plan timeline is equal to the provided timeline");

  // Teardown
  plan_free(&plan);
  timeline_free(&timeline);
}

/**
 * Tests the plan_to_json function
 */
void test_plan_to_json(void) {
  diag("Testing plan_to_json");

  diag("Building an empty plan");
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  struct Plan plan;
  plan_initialize(&plan, &timeline);

  // Checks
  json_t* j = plan_to_json(&plan);
  test_plan_json_shape(j);
  const json_t* j_timeline = json_object_get(j, "timeline");
  json_t* timeline_to_j = timeline_to_json(&timeline);
  ok(json_equal(j_timeline, timeline_to_j),
     "json value of timeline equals json timeline value in plan");
  const json_t* j_productions = json_object_get(j, "productions");
  cmp_ok(json_array_size(j_productions), "==", 0,
         "size of array \"productions\" is 0");

  // Teardown
  json_decref(j);
  json_decref(timeline_to_j);
  plan_free(&plan);
  timeline_free(&timeline);
}

/**
 * Tests the plan_from_json function
 */
void test_plan_from_json(void) {
  diag("Testing plan_from_json");

  // Setup
  diag("Building an empty plan");
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  struct Plan plan, json_plan;
  plan_initialize(&plan, &timeline);
  json_t* j = plan_to_json(&plan);
  plan_from_json(&json_plan, j);

  // Checks
  ok(plan_are_equal(&plan, &json_plan),
     "manually built plan and JSON plan are equal");

  // Teardown
  json_decref(j);
  plan_free(&plan);
  plan_free(&json_plan);
  timeline_free(&timeline);
}

int main(void) {
  test_plan_initialize();
  test_plan_to_json();
  done_testing();
}
