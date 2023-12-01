#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <jansson.h>

#include "component/link.h"
#include "component/zone.h"
#include "plan.h"
#include "scenario.h"
#include "timeline.h"
#include "unit.h"

// Usage
// -----

#define USAGE "NAME\n\
    simprod - simulate the energy production and transport through a network\n\
\n\
SYNOPSIS\n\
    simprod [target] [arguments] -t [json|dot]\n\
\n\
DESCRIPTION\n\
    Without argument, shows this help.\n\
\n\
    If the target is 'plan', the program displays information about a plan on\n\
    stdout. If no argument is provided, a plan on an empty scenario is used.\n\
    Otherwise, a valid JSON filepath can be provided, containing the plan to\n\
    be loaded.\n\
\n\
    If the target is 'scenario', the program displays information about a\n\
    scenario on stdout. If no argument is provided, an empty scenario is\n\
    used. Otherwise, a valid JSON filepath can be provided, containing the\n\
    scenario to be loaded.\n\
\n\
    The sub-command '-t' is only available for the target 'scenario' with its\n\
    two options 'json' or 'dot'. This sub-command allows the choice of an output\n\
    either in a json format or a dot format. If this sub-command is used without\n\
    any option, the json output format will be chosen by default.\n\
\n"

// Errors
// ------

/**
 * Reports an error about an unrecognized target
 *
 * @param target  The provided target
 */
void report_error_non_recognized_target(const char* target) {
  fprintf(stderr, "Unrecognized target: %s\n", target);
  fprintf(stderr, USAGE);
}

/**
 * Reports an error about having passed too many arguments
 *
 * @param target  The provided target
 */
void report_error_too_many_arguments(const char* target) {
  fprintf(stderr, "Too many arguments for target '%s'\n", target);
  fprintf(stderr, USAGE);
}

/**
 * Reports an error about having an unrecognized option for the sub-command "-t"
 *
 */
void report_error_non_recognized_option_for_t() {
  fprintf(stderr, "Unrecognized option for the sub-command \"-t\"\n");
  fprintf(stderr, USAGE);
}

/**
 * Reports an error about having an unrecognized option for the sub-command "-t"
 *
 * @param filename  The json filename meant to be created
 */
void report_error_writing_json_file(char * filename) {
  fprintf(stderr, "Error writing to file: %s\n", filename);
}

/**
 * Reports an error about loading a JSON value from a file
 *
 * @param error  The error found by Jansson
 */
void report_error_loading_json_from_file(json_error_t error) {
  fprintf(stderr, "Problem while loading JSON file: %s\n", error.text);
}

// Targets
// -------

/**
 * Indicates if the given target is supported
 *
 * @param target  The invoked target
 * @return        true if and only if the target is supported
 */
bool is_target_supported(const char* target) {
  return strcmp(target, "scenario") == 0 ||
         strcmp(target, "plan") == 0;
}

/**
 * Initializes an empty scenario with an empty timeline
 *
 * @param scenario  The scenario to initialize
 */
void initialize_empty_scenario(struct Scenario* scenario) {
  int durations[] = {};
  struct Timeline timeline;
  timeline_initialize(&timeline, 0, durations);
  scenario_initialize(scenario, &timeline);
  timeline_free(&timeline);
}

/**
 * Loads a scenario from an inputed JSON file.
 *
 * @param input_filename	The inputed JSON file
 * @param scenario		The scenario the JSON is loaded into
 * @return 1 if there is an error while loading the JSON file. If else, 0.
 */
int load_scenario_from_json (char * input_filename, struct Scenario * scenario) {
  json_error_t error;
  json_t * json_input = json_load_file(input_filename, 0, &error);
  if (!json_input) {
    report_error_loading_json_from_file(error);
    return 1;
  }
  scenario_from_json(scenario, json_input);
  json_decref(json_input);
  return 0;
}

/**
 * Processes the 'plan' target
 */
void process_plan_target(int argc, char* argv[]) {
  if (argc >= 4) {
    report_error_too_many_arguments("plan");
    exit(1);
  }

  json_t* json_output;
  struct Plan plan;
  if (argc == 2) {
    struct Timeline timeline;
    timeline_initialize(&timeline, 0, NULL);
    plan_initialize(&plan, &timeline);
    timeline_free(&timeline);
    json_output = plan_to_json(&plan);
  } else {
    const char* input_filename = argv[2];
    json_error_t error;
    json_t* json_input = json_load_file(input_filename, 0, &error);
    if (!json_input) {
      report_error_loading_json_from_file(error);
      exit(1);
    }
    plan_from_json(&plan, json_input);
    json_decref(json_input);
    json_output = plan_to_json(&plan);
  }
  json_dumpf(json_output, stdout, JSON_INDENT(2));
  printf("\n");
  json_decref(json_output);
  plan_free(&plan);
}

/**
 * Processes the 'scenario' target
 *
 * @param argc  The number of application arguments
 * @param argv  The application arguments
 */
void process_scenario_target(int argc, char* argv[]) {
  if (argc >= 6 || (argc >= 4 && strcmp(argv[3], "-t") != 0)) {
    report_error_too_many_arguments("scenario");
    exit(1);
  }

  struct Scenario scenario;
  if (argc <= 4 || ((argc == 5 && strcasecmp(argv[4], "json") == 0))) {
    json_t* json_output;
    if (argc == 2) {
      initialize_empty_scenario(&scenario);
      json_output = scenario_to_json(&scenario);
    } else {
        if (load_scenario_from_json(argv[2], &scenario) == 1) {
          exit(1);
        }
        json_output = scenario_to_json(&scenario);
    }
    json_dumpf(json_output, stdout, JSON_INDENT(2));
    printf("\n");
    json_decref(json_output);
  } else {
    if (strcasecmp(argv[4], "dot") == 0) {
      if (load_scenario_from_json(argv[2], &scenario) == 1) {
        exit(1);
      }
      char * dot_output = scenario_to_dot(&scenario);
      if (dot_output != NULL) {
        printf("%s", dot_output);
        free(dot_output);
      } else {
        printf("Error dot_output : dot_output is NULL !");
      }
    } else {
      report_error_non_recognized_option_for_t();
      exit(1);
    }
  }
  scenario_free(&scenario);
}

// Main
// ----

int main(int argc, char* argv[]) {
  if (argc == 1) {
    printf(USAGE);
    exit(0);
  } else if (!is_target_supported(argv[1])) {
    report_error_non_recognized_target(argv[1]);
    exit(1);
  }

  if (strcmp(argv[1], "plan") == 0) {
    process_plan_target(argc, argv);
  } else if (strcmp(argv[1], "scenario") == 0) {
    process_scenario_target(argc, argv);
  }
  return 0;
}
