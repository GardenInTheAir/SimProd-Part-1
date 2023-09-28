#include "zone.h"

#include <stdlib.h>

#include <check.h>

#include "timeline.h"

START_TEST(test_zone_initialize) {
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  mw expected_demands[] = {5.0, 10.0, 8.0};
  struct Zone zone;
  zone_initialize(&zone, "Z", &timeline, expected_demands);

  ck_assert_str_eq(zone.id, "Z");
  ck_assert_double_eq(zone.expected_demands[0], expected_demands[0]);
  ck_assert_double_eq(zone.expected_demands[1], expected_demands[1]);
  ck_assert_double_eq(zone.expected_demands[2], expected_demands[2]);
  ck_assert_msg(timeline_are_equal(zone.timeline, &timeline),
                "Expected timelines to be equal, but it is not");

  zone_free(&zone);
  timeline_free(&timeline);
} END_TEST

Suite* timeline_suite(void) {
  Suite* s;
  TCase* tc_core;
  s = suite_create("Zone");
  tc_core = tcase_create("Initialize");
  tcase_add_test(tc_core, test_zone_initialize);
  suite_add_tcase(s, tc_core);
  return s;
}

int main(void) {
  int num_failures;
  Suite* s;
  SRunner* sr;
  s = timeline_suite();
  sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  num_failures = srunner_ntests_failed(sr);
  srunner_free(sr);
  return num_failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
