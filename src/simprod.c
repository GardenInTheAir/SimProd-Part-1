#include <stdio.h>

#include "zone.h"
#include "timeline.h"
#include "unit.h"

int main(void) {
  unsigned int num_future_timesteps = 3;
  int durations[] = {10, 30, 60};
  mw expected_demands[] = {5.0, 10.0, 8.0};
  struct Timeline* timeline = create_timeline(num_future_timesteps, durations);
  print_timeline(timeline);
  struct Zone* zone = zone_create("Z", timeline, expected_demands);
  zone_print(zone);
  zone_delete(&zone);
  delete_timeline(&timeline);
  return 0;
}
