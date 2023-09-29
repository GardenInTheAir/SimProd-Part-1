#include <stdio.h>

#include "component/link.h"
#include "component/zone.h"
#include "scenario.h"
#include "timeline.h"
#include "unit.h"

int main(void) {
  unsigned int num_future_timesteps = 3;
  int durations[] = {10, 30, 60};
  mw expected_demands[] = {5.0, 10.0, 8.0};
  struct Timeline timeline;

  timeline_initialize(&timeline, num_future_timesteps, durations);
  timeline_print(&timeline);

  struct Zone zone1, zone2;
  zone_initialize(&zone1, "Z1", &timeline, expected_demands);
  zone_initialize(&zone2, "Z2", &timeline, expected_demands);
  zone_print(&zone1);
  zone_print(&zone2);

  struct Link link;
  link_initialize(&link, "Z1->Z2", &timeline, &zone1, &zone2);
  link_print(&link);

  struct Scenario scenario;
  scenario_initialize(&scenario, &timeline);
  scenario_add_zone(&scenario, &zone1);
  scenario_print(&scenario);

  link_free(&link);
  zone_free(&zone1);
  zone_free(&zone2);
  timeline_free(&timeline);
  scenario_free(&scenario);
  return 0;
}
