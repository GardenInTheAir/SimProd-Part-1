#include "link.h"

#include <stdlib.h>

#include <check.h>

#include "component/zone.h"
#include "timeline.h"

START_TEST(test_link_initialize) {
  // Setup
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  mw expected_demands[] = {5.0, 10.0, 8.0};
  struct Zone zone1, zone2;
  zone_initialize(&zone1, "Z1", &timeline, expected_demands);
  zone_initialize(&zone2, "Z2", &timeline, expected_demands);
  struct Link link;
  link_initialize(&link, "Z1->Z2", &timeline, &zone1, &zone2);

  // Checks
  ck_assert_str_eq(link.id, "Z1->Z2");
  ck_assert(timeline_are_equal(link.timeline, &timeline));
  ck_assert_msg(link.source == &zone1,
                "Expected %p == %p", link.source, &zone1);
  ck_assert_msg(link.target == &zone2,
                "Expected %p == %p", link.target, &zone2);

  // Teardown
  link_free(&link);
  zone_free(&zone1);
  zone_free(&zone2);
  timeline_free(&timeline);
} END_TEST

Suite* suite(void) {
  Suite* s;
  TCase* tc_initialize;
  s = suite_create("Link");
  tc_initialize = tcase_create("link_initialize");
  tcase_add_test(tc_initialize, test_link_initialize);
  suite_add_tcase(s, tc_initialize);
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
