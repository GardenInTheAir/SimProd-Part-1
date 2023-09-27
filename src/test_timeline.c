#include "timeline.h"

#include <stdlib.h>

#include <check.h>

START_TEST(test_timeline_initialization) {
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  ck_assert_int_eq(timeline.future_durations[0], 10);
  ck_assert_int_eq(timeline.future_durations[1], 30);
  ck_assert_int_eq(timeline.future_durations[2], 60);
} END_TEST

Suite* timeline_suite(void) {
  Suite* s;
  TCase* tc_core;
  s = suite_create("Timeline");
  tc_core = tcase_create("Initialization");
  tcase_add_test(tc_core, test_timeline_initialization);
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
