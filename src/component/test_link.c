#include "link.h"

#include <stdlib.h>

#include <tap.h>

#include "component/zone.h"
#include "timeline.h"

/**
 * Tests the link_initialize function
 */
void test_link_initialize(void) {
  diag("Testing link_initialize");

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
  is(link.id, "Z1->Z2", "zone identifier is \"Z1->Z2\"");
  ok(timeline_are_equal(link.timeline, &timeline),
     "zone timeline is equal to provided timeline");
  ok(zone_are_equal(link.source, &zone1),
     "source zone of link is equal to zone Z1");
  ok(zone_are_equal(link.target, &zone2),
     "target zone of link is equal to zone Z2");

  // Teardown
  link_free(&link);
  zone_free(&zone1);
  zone_free(&zone2);
  timeline_free(&timeline);
}

int main(void) {
  test_link_initialize();
  done_testing();
}
