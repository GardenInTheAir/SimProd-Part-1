#include "timeline.h"

#include <stdlib.h>

#include <check.h>

START_TEST(test_timeline_initialize) {
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  ck_assert_int_eq(timeline.future_durations[0], 10);
  ck_assert_int_eq(timeline.future_durations[1], 30);
  ck_assert_int_eq(timeline.future_durations[2], 60);
  timeline_free(&timeline);
} END_TEST

START_TEST(test_timeline_are_equal) {
  int durations1[] = {10, 20, 30},
      durations2[] = {10, 30, 60};
  struct Timeline timeline1, timeline2, timeline3;
  timeline_initialize(&timeline1, 3, durations1);
  timeline_initialize(&timeline2, 3, durations1);
  timeline_initialize(&timeline3, 3, durations2);
  ck_assert_msg(timeline_are_equal(&timeline1, &timeline1),
                "Expected timeline to be equal to itself, but it is not");
  ck_assert_msg(timeline_are_equal(&timeline1, &timeline2),
                "Expected timelines to be equal, but they are not");
  ck_assert_msg(!timeline_are_equal(&timeline1, &timeline3),
                "Expected timelines to be not equal, but they are");

  timeline_free(&timeline1);
  timeline_free(&timeline2);
  timeline_free(&timeline3);
} END_TEST

START_TEST(test_timeline_copy) {
  int durations[] = {10, 30, 60};
  struct Timeline timeline1, timeline2;
  timeline_initialize(&timeline1, 3, durations);
  timeline_copy(&timeline2, &timeline1);
  ck_assert_msg(timeline_are_equal(&timeline1, &timeline2),
                "Expected timelines to be equal, but they are not");
  timeline_free(&timeline1);
  timeline_free(&timeline2);
} END_TEST

Suite* timeline_suite(void) {
  Suite* s;
  TCase* tc_initialize,
       * tc_are_equal,
       * tc_copy;
  s = suite_create("Timeline");
  tc_initialize = tcase_create("timeline_initialize");
  tcase_add_test(tc_initialize, test_timeline_initialize);
  suite_add_tcase(s, tc_initialize);
  tc_are_equal = tcase_create("timeline_are_equal");
  tcase_add_test(tc_are_equal, test_timeline_are_equal);
  suite_add_tcase(s, tc_are_equal);
  tc_copy = tcase_create("timeline_copy");
  tcase_add_test(tc_copy, test_timeline_copy);
  suite_add_tcase(s, tc_copy);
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
