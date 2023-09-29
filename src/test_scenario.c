#include "timeline.h"

#include <stdlib.h>

#include <check.h>

#include "component/zone.h"
#include "scenario.h"
#include "unit.h"

START_TEST(test_scenario_initialize) {
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  struct Scenario scenario;
  scenario_initialize(&scenario, &timeline);
  ck_assert_msg(timeline_are_equal(&scenario.timeline, &timeline),
                "Expected timelines to be equal, but they are not");
  ck_assert_int_eq(scenario.num_zones, 0);
  scenario_free(&scenario);
  timeline_free(&timeline);
} END_TEST

START_TEST(test_scenario_add_zone) {
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);

  mw expected_demands[] = {5.0, 6.0, 7.0};
  struct Zone zone;
  zone_initialize(&zone, "Z", &timeline, expected_demands);

  struct Scenario scenario;
  scenario_initialize(&scenario, &timeline);
  scenario_add_zone(&scenario, &zone);
  ck_assert_int_eq(scenario.num_zones, 1);
  ck_assert_msg(zone_are_equal(&scenario.zones[0], &zone),
                "Expected zones to be equal, but they are not");

  scenario_free(&scenario);
  zone_free(&zone);
  timeline_free(&timeline);
} END_TEST

Suite* scenario_suite(void) {
  Suite* s;
  TCase* tc_initialize,
       * tc_add_zone;
  s = suite_create("Scenario");
  tc_initialize = tcase_create("scenario_initialize");
  tcase_add_test(tc_initialize, test_scenario_initialize);
  suite_add_tcase(s, tc_initialize);
  tc_add_zone = tcase_create("scenario_add_zone");
  tcase_add_test(tc_add_zone, test_scenario_add_zone);
  suite_add_tcase(s, tc_add_zone);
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
