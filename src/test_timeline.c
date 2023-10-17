#include "timeline.h"

#include <stdlib.h>

#include <tap.h>

/**
 * Tests the timeline_initialize function
 */
void test_timeline_initialize(void) {
  diag("Testing timeline_initialize");

  // Setup
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);

  // Checks
  cmp_ok(timeline.future_durations[0], "==", 10,
         "first duration of timeline is as given");
  cmp_ok(timeline.future_durations[1], "==", 30,
         "second duration of timeline is as given");
  cmp_ok(timeline.future_durations[2], "==", 60,
         "third duration of timeline is as given");

  // Teardown
  timeline_free(&timeline);
}

/**
 * Tests the timeline_are_equal function
 */
void test_timeline_are_equal(void) {
  diag("Testing timeline_are_equal");

  // Setup
  int durations1[] = {10, 20, 30},
      durations2[] = {10, 30, 60};
  struct Timeline timeline1, timeline2, timeline3;
  timeline_initialize(&timeline1, 3, durations1);
  timeline_initialize(&timeline2, 3, durations1);
  timeline_initialize(&timeline3, 3, durations2);

  // Checks
  ok(timeline_are_equal(&timeline1, &timeline1),
     "timeline is equal to itself");
  ok(timeline_are_equal(&timeline1, &timeline2),
     "timelines with same durations are equal");
  ok(!timeline_are_equal(&timeline1, &timeline3),
     "timelines with different durations are not equal");

  // Teardown
  timeline_free(&timeline1);
  timeline_free(&timeline2);
  timeline_free(&timeline3);
}

/**
 * Tests the timeline_copy function
 */
void test_timeline_copy(void) {
  diag("Testing timeline_copy");

  // Setup
  int durations[] = {10, 30, 60};
  struct Timeline timeline1, timeline2;
  timeline_initialize(&timeline1, 3, durations);
  timeline_copy(&timeline2, &timeline1);

  // Checks
  ok(timeline_are_equal(&timeline1, &timeline2),
     "copied timeline is equal to original timeline");

  // Teardown
  timeline_free(&timeline1);
  timeline_free(&timeline2);
}

int main(void) {
  test_timeline_initialize();
  test_timeline_are_equal();
  test_timeline_copy();
  done_testing();
}
