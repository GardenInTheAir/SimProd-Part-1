#include "timeline.h"

#include <stdlib.h>

#include <check.h>

#include "scenario.h"

START_TEST(test_scenario_initialize) {
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  struct Scenario scenario;
  scenario_initialize(&scenario, &timeline);
  ck_assert_msg(timeline_are_equal(scenario.timeline, &timeline),
                "Expected timelines to be equal, but they are not");
  scenario_free(&scenario);
  timeline_free(&timeline);
} END_TEST

Suite* scenario_suite(void) {
  Suite* s;
  TCase* tc_core;
  s = suite_create("Scenario");
  tc_core = tcase_create("Initialize");
  tcase_add_test(tc_core, test_scenario_initialize);
  suite_add_tcase(s, tc_core);
  return s;
}

int main(void) {
  int num_failures;
  Suite* s;
  SRunner* sr;
  s = scenario_suite();
  sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  num_failures = srunner_ntests_failed(sr);
  srunner_free(sr);
  return num_failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
