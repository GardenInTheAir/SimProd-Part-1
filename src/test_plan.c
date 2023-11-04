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

  diag("Building a plan on an empty scenario");
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  struct Plan plan;
  plan_initialize(&plan, &timeline);

  // Checks
  json_t* j = plan_to_json(&plan);
  ok(json_is_object(j), "json value is an object");
  cmp_ok(json_object_size(j), "==", 2, "json object has size 2");
  const json_t* j_timeline = json_object_get(j, "timeline");
  ok(j_timeline != NULL, "json value has key \"timeline\"");
  json_t* timeline_to_j = timeline_to_json(&timeline);
  ok(json_equal(j_timeline, timeline_to_j),
     "json value of timeline equals json timeline value in plan");

  // Teardown
  json_decref(j);
  json_decref(timeline_to_j);
  plan_free(&plan);
  timeline_free(&timeline);
}

int main(void) {
  test_plan_initialize();
  test_plan_to_json();
  done_testing();
}
