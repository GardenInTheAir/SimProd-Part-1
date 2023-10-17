#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <jansson.h>

#include "component/link.h"
#include "component/zone.h"
#include "scenario.h"
#include "timeline.h"
#include "unit.h"

#define USAGE "NAME\n\
    simprod - simulate the energy production and transport through a network\n\
\n\
SYNOPSIS\n\
    simprod [scenario]\n\
\n\
DESCRIPTION\n\
    Without argument, shows this help\n\
    With target 'scenario', produces the scenario on stdout\n"

/**
 * Reports an error about an unrecognized target and stops the program
 *
 * @param target  The provided target
 */
void report_error_non_recognized_target_and_exit(const char* target) {
  fprintf(stderr, "Unrecognized target: %s\n", target);
  fprintf(stderr, USAGE);
  exit(1);
}

int main(int argc, char* argv[]) {
  int durations[] = {10, 30, 60};
  struct Timeline timeline;
  timeline_initialize(&timeline, 3, durations);
  struct Scenario scenario;
  scenario_initialize(&scenario, &timeline);
  if (argc == 1)
    printf(USAGE);
  else if (strcmp(argv[1], "scenario") == 0) {
    json_t* j = scenario_to_json(&scenario);
    json_dumpf(j, stdout, JSON_INDENT(2));
    json_decref(j);
    printf("\n");
  } else
    report_error_non_recognized_target_and_exit(argv[1]);
  scenario_free(&scenario);
  timeline_free(&timeline);
  return 0;
}
