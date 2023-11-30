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
    simprod [target] [arguments] \n\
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
    format either in a .json file or a .dot file. If this sub-command is used\n\
    without any option, the json output format will be chosen by default.\n\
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

// Filename manipulations
// ----------------------

/*
 * removes extension from the name of the inputed file.
 *
 * @param input_filename	The name of the inputed file
 */
void remove_extension_input_filename(char * input_filename) {
  const char * suffix_to_remove = ".json";
  size_t suffix_length = strlen(suffix_to_remove);

  size_t input_filename_length = strlen(input_filename);
    if (input_filename_length >= suffix_length &&
      strncmp(input_filename + input_filename_length - suffix_length, suffix_to_remove, suffix_length) == 0) {
      input_filename[input_filename_length - suffix_length] = '\0';
    }
}

// File path manipulations
// -----------------------

/*
 * Extracts the name of the executable file from its path.
 *
 * @param path		The path of the executable file
 * @param result	The buffer where the extracted name is saved
 * @param result_size	The size of the buffer
 */
void extract_executable_name(const char* path, char* result, size_t result_size) {
    const char* last_slash = strrchr(path, '/');
    if (last_slash != NULL) {
        strncpy(result, last_slash + 1, result_size - 1);
        result[result_size - 1] = '\0';
    } else {
        strncpy(result, path, result_size - 1);
        result[result_size - 1] = '\0';
    }
}

/*
 * Removes the name of the executable file from its path.
 *
 * @param path	The path of the executable file
 */
void remove_executable_name(const char* path) {
  char* last_slash = strrchr(path, '/');
  if (last_slash != NULL) {
    *last_slash = '\0';
  }
}

/*
 * Gets the complete path of the output file to be generated depending on the
 * inputed filename.
 *
 * @param input_filename	The name of the inputed file
 */
char * get_output_file_path(char * input_filename) {
  char path[] = __FILE__;
  remove_executable_name(path);
  
  char extracted_filename[strlen(input_filename)];
  extract_executable_name(input_filename,extracted_filename,strlen(input_filename)+1);
  
  size_t path_length = strlen(path);
  size_t extracted_filename_length = strlen(extracted_filename);
  size_t constant_part_length = strlen("/../examples/_output.json");
  size_t needed_size = path_length + extracted_filename_length + constant_part_length + 1;

  char * output_file_path = malloc(needed_size);
  snprintf(output_file_path, needed_size, "%s/../examples/%s_output.json", path, extracted_filename);

  return output_file_path;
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
  if (argc >= 6) {
    report_error_too_many_arguments("scenario");
    exit(1);
  }

  struct Scenario scenario;
  if (argc <= 4 || ((argc == 5 && strcasecmp(argv[4], "json") == 0))) {
    json_t* json_output;
    if (argc == 2) {
      initialize_empty_scenario(&scenario);
      json_output = scenario_to_json(&scenario);
      json_dumpf(json_output, stdout, JSON_INDENT(2));
      printf("\n");
      json_decref(json_output);
      scenario_free(&scenario);
    } else {
      char* input_filename = argv[2];
      json_error_t error;
      json_t* json_input = json_load_file(input_filename, 0, &error);
      if (!json_input) {
        report_error_loading_json_from_file(error);
        exit(1);
      }
      scenario_from_json(&scenario, json_input);
      json_decref(json_input);
      json_output = scenario_to_json(&scenario);
      if (argc == 3) {
        json_dumpf(json_output, stdout, JSON_INDENT(2));
        printf("\n");
      } else {
        remove_extension_input_filename(input_filename);
        char * output_file_path = get_output_file_path(input_filename);
        if (json_dump_file(json_output, output_file_path, JSON_INDENT(2)) != 0) {
          report_error_writing_json_file(output_file_path);
          json_decref(json_output);
          scenario_free(&scenario);
          exit(1);
        }
        free(output_file_path);
      }
      json_decref(json_output);
      scenario_free(&scenario);
    }
  } else {
    if (strcasecmp(argv[4], "dot") == 0) {
      printf("TO BE DONE... CREATING .DOT FILE\n");
    } else {
      report_error_non_recognized_option_for_t();
      exit(1);
    }
  }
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
