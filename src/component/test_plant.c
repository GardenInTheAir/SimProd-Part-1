#include "plant.h"

#include <stdlib.h>

#include <check.h>

#include "timeline.h"
#include "zone.h"

START_TEST(test_plant_initialize) {
  // Setup
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  mw expected_demands[] = {5.0, 10.0, 8.0};
  struct Zone zone;
  zone_initialize(&zone, "Z", &timeline, expected_demands);
  mw powers[] = {2.0, 3.0, 4.0};
  struct Plant plant;
  plant_initialize(&plant, "P", &timeline, &zone, powers);

  // Checks
  ck_assert_str_eq(plant.id, "P");
  ck_assert(timeline_are_equal(plant.timeline, &timeline));
  ck_assert(zone_are_equal(plant.zone, &zone));
  ck_assert_double_eq(plant.powers[0], powers[0]);
  ck_assert_double_eq(plant.powers[1], powers[1]);
  ck_assert_double_eq(plant.powers[2], powers[2]);

  // Teardown
  plant_free(&plant);
  zone_free(&zone);
  timeline_free(&timeline);
} END_TEST

START_TEST(test_plant_are_equal) {
  // Setup
  int durations[] = {10, 30, 60};
  struct Timeline timeline1, timeline2;
  timeline_initialize(&timeline1, 2, durations);
  timeline_initialize(&timeline2, 3, durations);
  mw expected_demands[] = {1.0, 2.0, 3.0};
  mw powers1[] = {4.0, 5.0, 6.0},
     powers2[] = {7.0, 8.0, 9.0};
  struct Zone zone1, zone2;
  zone_initialize(&zone1, "Z1", &timeline1, expected_demands);
  zone_initialize(&zone2, "Z2", &timeline1, expected_demands);
  struct Plant plant1, plant2, plant3, plant4, plant5, plant6;
  plant_initialize(&plant1, "P1", &timeline1, &zone1, powers1);
  plant_initialize(&plant2, "P1", &timeline1, &zone1, powers1);
  plant_initialize(&plant3, "P3", &timeline1, &zone1, powers1);
  plant_initialize(&plant4, "P1", &timeline2, &zone1, powers1);
  plant_initialize(&plant5, "P1", &timeline1, &zone2, powers1);
  plant_initialize(&plant6, "P1", &timeline1, &zone1, powers2);

  // Test cases
  struct test_case {
    const struct Plant *plant1;
    const struct Plant *plant2;
    bool equal;
  };
  struct test_case test_cases[6] = {
    {&plant1, &plant1, true},
    {&plant1, &plant2, true},
    {&plant1, &plant3, false},
    {&plant1, &plant4, false},
    {&plant1, &plant5, false},
    {&plant1, &plant6, false},
  };
  int ntc = sizeof(test_cases) / sizeof(struct test_case);

  // Checks
  for (int tc = 0; tc < ntc; ++tc)
    ck_assert(plant_are_equal(test_cases[tc].plant1, test_cases[tc].plant2)
              == test_cases[tc].equal);

  // Teardown
  plant_free(&plant1);
  plant_free(&plant2);
  plant_free(&plant3);
  plant_free(&plant4);
  plant_free(&plant5);
  plant_free(&plant6);
  zone_free(&zone1);
  zone_free(&zone2);
  timeline_free(&timeline1);
  timeline_free(&timeline2);
} END_TEST

Suite* suite(void) {
  Suite* s;
  TCase* tc_initialize,
       * tc_are_equal;
  s = suite_create("Plant");
  // plant_initialize
  tc_initialize = tcase_create("plant_initialize");
  tcase_add_test(tc_initialize, test_plant_initialize);
  suite_add_tcase(s, tc_initialize);
  // plant_are_equal
  tc_are_equal = tcase_create("plant_are_equal");
  tcase_add_test(tc_are_equal, test_plant_are_equal);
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
