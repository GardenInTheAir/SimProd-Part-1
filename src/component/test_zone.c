#include "zone.h"

#include <stdio.h>
#include <stdlib.h>

#include <check.h>

#include "timeline.h"

START_TEST(test_zone_initialize) {
  // Setup
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  mw expected_demands[] = {5.0, 10.0, 8.0};
  struct Zone zone;
  zone_initialize(&zone, "Z", &timeline, expected_demands);

  // Checks
  ck_assert_str_eq(zone.id, "Z");
  ck_assert_double_eq(zone.expected_demands[0], expected_demands[0]);
  ck_assert_double_eq(zone.expected_demands[1], expected_demands[1]);
  ck_assert_double_eq(zone.expected_demands[2], expected_demands[2]);
  ck_assert(timeline_are_equal(zone.timeline, &timeline));

  // Teardown
  zone_free(&zone);
  timeline_free(&timeline);
} END_TEST

START_TEST(test_zone_are_equal) {
  // Setup
  int durations[] = {10, 30, 60};
  struct Timeline timeline1, timeline2;
  timeline_initialize(&timeline1, 2, durations);
  timeline_initialize(&timeline2, 3, durations);
  mw expected_demands1[] = {5.0, 10.0, 8.0},
     expected_demands2[] = {5.0, 6.0, 8.0};
  struct Zone zone1, zone2, zone3, zone4, zone5;
  zone_initialize(&zone1, "Z", &timeline1, expected_demands1);
  zone_initialize(&zone2, "Z", &timeline1, expected_demands1);
  zone_initialize(&zone3, "Z'", &timeline1, expected_demands1);
  zone_initialize(&zone4, "Z'", &timeline2, expected_demands1);
  zone_initialize(&zone5, "Z'", &timeline1, expected_demands2);

  // Test cases
  struct test_case {
    const struct Zone *zone1;
    const struct Zone *zone2;
    bool equal;
  };
  struct test_case test_cases[] = {
    {&zone1, &zone1, true},
    {&zone1, &zone2, true},
    {&zone1, &zone3, false},
    {&zone1, &zone4, false},
    {&zone1, &zone5, false},
  };
  int ntc = sizeof(test_cases) / sizeof(struct test_case);

  // Checks
  for (int tc = 0; tc < ntc; ++tc)
    ck_assert(zone_are_equal(test_cases[tc].zone1, test_cases[tc].zone2)
              == test_cases[tc].equal);

  // Teardown
  zone_free(&zone1);
  zone_free(&zone2);
  zone_free(&zone3);
  zone_free(&zone4);
  zone_free(&zone5);
  timeline_free(&timeline1);
  timeline_free(&timeline2);
} END_TEST

Suite* suite(void) {
  Suite* s;
  TCase* tc_initialize,
       * tc_are_equal;
  s = suite_create("Zone");
  // zone_initialize
  tc_initialize = tcase_create("zone_initialize");
  tcase_add_test(tc_initialize, test_zone_initialize);
  suite_add_tcase(s, tc_initialize);
  // zone_are_equal
  tc_are_equal = tcase_create("zone_are_equal");
  tcase_add_test(tc_are_equal, test_zone_are_equal);
  suite_add_tcase(s, tc_are_equal);
  return s;
}

int main(void) {
  int num_failures;
  Suite* s;
  SRunner* sr;
  s = suite();
  sr = srunner_create(s);
  srunner_run_all(sr, CK_NORMAL);
  num_failures = srunner_ntests_failed(sr);
  srunner_free(sr);
  return num_failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
