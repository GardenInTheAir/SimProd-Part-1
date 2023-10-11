#include "plant.h"

#include <stdlib.h>

#include <check.h>

#include "timeline.h"
#include "zone.h"

START_TEST(test_plant_initialize) {
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  mw expected_demands[] = {5.0, 10.0, 8.0};
  struct Zone zone;
  zone_initialize(&zone, "Z", &timeline, expected_demands);
  mw powers[] = {2.0, 3.0, 4.0};
  struct Plant plant;
  plant_initialize(&plant, "P", &timeline, &zone, powers);

  ck_assert_str_eq(plant.id, "P");
  ck_assert(timeline_are_equal(plant.timeline, &timeline));
  ck_assert(zone_are_equal(plant.zone, &zone));
  ck_assert_double_eq(plant.powers[0], powers[0]);
  ck_assert_double_eq(plant.powers[1], powers[1]);
  ck_assert_double_eq(plant.powers[2], powers[2]);

  plant_free(&plant);
  zone_free(&zone);
  timeline_free(&timeline);
} END_TEST

Suite* suite(void) {
  Suite* s;
  TCase* tc_initialize;
  s = suite_create("Plant");
  tc_initialize = tcase_create("plant_initialize");
  tcase_add_test(tc_initialize, test_plant_initialize);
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
