#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <jansson.h>

#include "component/link.h"
#include "component/zone.h"
#include "plan.h"
#include "scenario.h"
#include "timeline.h"
#include "unit.h"

#define USAGE "NAME\n\
    simprod - simulate the energy production and transport through a network\n\
\n\
SYNOPSIS\n\
    simprod [target]\n\
\n\
DESCRIPTION\n\
    Without argument, shows this help\n\
    With target 'plan', produces the plan on stdout\n\
    With target 'scenario', produces the scenario on stdout\n"

/**
 * Reports an error about an unrecognized target
 *
 * @param target  The provided target
 */
void report_error_non_recognized_target(const char* target) {
  fprintf(stderr, "Unrecognized target: %s\n", target);
  fprintf(stderr, USAGE);
}

int main(int argc, char* argv[]) {
  if (argc == 1) {
    printf(USAGE);
    exit(0);
  } else if (strcmp(argv[1], "scenario") != 0 &&
             strcmp(argv[1], "plan") != 0) {
    report_error_non_recognized_target(argv[1]);
    exit(1);
  }

  int durations[] = {};
  struct Timeline timeline;
  timeline_initialize(&timeline, 0, durations);
  struct Scenario scenario;
  scenario_initialize(&scenario, &timeline);
  if (strcmp(argv[1], "scenario") == 0) {
    json_t* j = scenario_to_json(&scenario);
    json_dumpf(j, stdout, JSON_INDENT(2));
    printf("\n");
    json_decref(j);
  } else if (strcmp(argv[1], "plan") == 0) {
    struct Plan plan;
    plan_initialize(&plan, &scenario);
    json_t* j = plan_to_json(&plan);
    json_dumpf(j, stdout, JSON_INDENT(2));
    printf("\n");
    json_decref(j);
    plan_free(&plan);
  }
  scenario_free(&scenario);
  timeline_free(&timeline);
  return 0;
}
