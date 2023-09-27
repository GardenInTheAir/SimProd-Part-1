#include "timeline.h"

#include <check.h>

START_TEST(test_timeline_creation) {
  int durations[] = {10, 30, 60};
  struct Timeline* timeline = create_timeline(3, durations);
  ck_assert_int_eq(timeline->future_durations[0], 10);
  ck_assert_int_eq(timeline->future_durations[1], 30);
  ck_assert_int_eq(timeline->future_durations[2], 60);
} END_TEST

int main(void) {
  return 0;
}
