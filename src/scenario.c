#include "scenario.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#include "timeline.h"
#include "validation.h"
#include "utils/string_array.h"
#include "unit.h"

// Helpers
// -------

/**
 * Adds links from a JSON value to a scenario
 *
 * @param scenario  The scenario to which the links are added
 * @param j_links   The JSON value containing the links
 */
void scenario_add_links_from_json(struct Scenario* scenario,
                                  const json_t* j_links) {
  ensure_json_is_array(j_links);
  int num_links = json_array_size(j_links);
  for (int l = 0; l < num_links; ++l) {
    json_t* j_link = json_array_get(j_links, l);
    const char* source_z_id = json_string_value(
      json_object_get(j_link, JSON_LINK_SOURCE));
    const char* target_z_id = json_string_value(
      json_object_get(j_link, JSON_LINK_TARGET));
    const struct Zone* source_zone = scenario_zone_by_id(scenario, source_z_id);
    const struct Zone* target_zone = scenario_zone_by_id(scenario, target_z_id);
    struct Link link;
    link_from_json(&link, source_zone, target_zone, j_link);
    scenario_add_link(scenario, &link);
    link_free(&link);
  }
}

/**
 * Adds plants from a JSON value to a scenario
 *
 * @param scenario  The scenario to which the plants are added
 * @param j_plants  The JSON value containing the plants
 */
void scenario_add_plants_from_json(struct Scenario* scenario,
                                   const json_t* j_plants) {
  ensure_json_is_array(j_plants);
  int num_plants = json_array_size(j_plants);
  for (int p = 0; p < num_plants; ++p) {
    json_t* j_plant = json_array_get(j_plants, p);
    const char* z_id = json_string_value(json_object_get(j_plant,
                                                         JSON_PLANT_ZONE));
    const struct Zone* zone = scenario_zone_by_id(scenario, z_id);
    struct Plant plant;
    plant_from_json(&plant, &scenario->timeline, zone, j_plant);
    scenario_add_plant(scenario, &plant);
    plant_free(&plant);
  }
}

/**
 * Adds zones from a JSON value to a scenario
 *
 * @param scenario  The scenario to which the zones are added
 * @param j_zones   The JSON value containing the zones
 */
void scenario_add_zones_from_json(struct Scenario* scenario,
                                  const json_t* j_zones) {
  ensure_json_is_array(j_zones);
  int num_zones = json_array_size(j_zones);
  for (int z = 0; z < num_zones; ++z) {
    json_t* j_zone = json_array_get(j_zones, z);
    struct Zone zone;
    zone_from_json(&zone, &scenario->timeline, j_zone);
    scenario_add_zone(scenario, &zone);
    zone_free(&zone);
  }
}

// Initialization
// --------------

void scenario_initialize(struct Scenario* scenario,
                         const struct Timeline* timeline) {
  timeline_copy(&scenario->timeline, timeline);
  scenario->num_links = 0;
  scenario->num_plants = 0;
  scenario->num_zones = 0;
}

void scenario_from_json(struct Scenario* scenario, json_t* j) {
  ensure_json_is_object(j);
  ensure_json_object_contains_key(j, JSON_SCENARIO_TIMELINE);
  json_t* j_timeline = json_object_get(j, JSON_SCENARIO_TIMELINE);
  struct Timeline timeline;
  timeline_from_json(&timeline, j_timeline);
  scenario_initialize(scenario, &timeline);
  timeline_free(&timeline);
  const json_t* j_zones = json_object_get(j, JSON_SCENARIO_ZONES);
  if (j_zones != NULL)
    scenario_add_zones_from_json(scenario, j_zones);
  const json_t* j_links = json_object_get(j, JSON_SCENARIO_LINKS);
  if (j_links != NULL)
    scenario_add_links_from_json(scenario, j_links);
  const json_t* j_plants = json_object_get(j, JSON_SCENARIO_PLANTS);
  if (j_plants != NULL)
    scenario_add_plants_from_json(scenario, j_plants);
}

// Destruction
// -----------

void scenario_free(struct Scenario* scenario) {
  for (int p = 0; p < scenario->num_plants; ++p)
    plant_free(scenario->plants + p);
  for (int z = 0; z < scenario->num_zones; ++z)
    zone_free(scenario->zones + z);
  timeline_free(&scenario->timeline);
}

// Modifiers
// ---------

void scenario_add_link(struct Scenario* scenario, const struct Link* link) {
  link_copy(scenario->links + scenario->num_links, link);
  ++scenario->num_links;
}

void scenario_add_plant(struct Scenario* scenario,
                        const struct Plant* plant) {
  plant_copy(scenario->plants + scenario->num_plants, plant);
  ++scenario->num_plants;
}

void scenario_add_zone(struct Scenario* scenario,
                       const struct Zone* zone) {
  zone_copy(scenario->zones + scenario->num_zones, zone);
  ++scenario->num_zones;
}

// Accessors
// ---------

const struct Zone* scenario_zone_by_id(const struct Scenario* scenario,
                                       const char* id) {
  for (int z = 0; z < scenario->num_zones; ++z)
    if (strcmp(scenario->zones[z].id, id) == 0)
      return scenario->zones + z;
  return NULL;
}

bool scenario_are_equal(const struct Scenario* scenario1,
                        const struct Scenario* scenario2) {
  if (!timeline_are_equal(&scenario1->timeline, &scenario2->timeline))
    return false;
  if (scenario1->num_links != scenario2->num_links)
    return false;
  for (int l = 0; l < scenario1->num_links; ++l)
    if (!link_are_equal(scenario1->links + l, scenario2->links + l))
      return false;
  if (scenario1->num_plants != scenario2->num_plants)
    return false;
  for (int p = 0; p < scenario1->num_plants; ++p)
    if (!plant_are_equal(scenario1->plants + p, scenario2->plants + p))
      return false;
  if (scenario1->num_zones != scenario2->num_zones)
    return false;
  for (int z = 0; z < scenario1->num_zones; ++z)
    if (!zone_are_equal(scenario1->zones + z, scenario2->zones + z))
      return false;
  return true;
}

void scenario_print(const struct Scenario* scenario) {
  printf("A scenario with the following components:\n  ");
  timeline_print(&scenario->timeline);
  for (unsigned int p = 0; p < scenario->num_plants; ++p)
    plant_print(scenario->plants + p);
  for (unsigned int z = 0; z < scenario->num_zones; ++z)
    zone_print(scenario->zones + z);
}

// JSON serialization
// ------------------

json_t* scenario_to_json(const struct Scenario* scenario) {
  json_t* jlinks = json_array();
  for (int l = 0; l < scenario->num_links; ++l)
    json_array_append_new(jlinks, link_to_json(scenario->links + l));
  json_t* jplants = json_array();
  for (int p = 0; p < scenario->num_plants; ++p)
    json_array_append_new(jplants, plant_to_json(scenario->plants + p));
  json_t* jzones = json_array();
  for (int z = 0; z < scenario->num_zones; ++z)
    json_array_append_new(jzones, zone_to_json(scenario->zones + z));
  return json_pack("{s:o,s:o,s:o,s:o}",
                   JSON_SCENARIO_LINKS,
                   jlinks,
                   JSON_SCENARIO_PLANTS,
                   jplants,
                   JSON_SCENARIO_TIMELINE,
                   timeline_to_json(&scenario->timeline),
                   JSON_SCENARIO_ZONES,
                   jzones);
}

//////////////////////////////////////////
char * string_timeline_future_durations(int* future_durations) {
  // Allocate memory for the concatenated string
    char * string_future_durations = malloc(sizeof(future_durations) * 20 + sizeof(future_durations) - 1);  // Assuming a maximum of 20 characters per future duration and a comma between them

    if (string_future_durations == NULL) {
        fprintf(stderr, "Error in memory allocation.\n");
        exit(1);
    }

    // Initialize the string
    string_future_durations[0] = '\0';

    // Concatenate each future duration to the string
    for (int i = 0; i < sizeof(string_future_durations); ++i) {
        char temp_str[20];
        snprintf(temp_str, sizeof(temp_str), "%d", future_durations[i]);

        // Concatenate the current duration to the string
        strcat(string_future_durations, temp_str);

        // Add a comma between durations (except for the last one)
        if (i < sizeof(string_future_durations) - 1) {
            strcat(string_future_durations, ",");
        }
    }

    return string_future_durations;
}

/////////////////////////////////////
char* string_mw(const mw* array, int size) {
    // Allocate memory for the concatenated string
    char* concatenated_mw_str = malloc(size * 20 + size - 1);  // Assuming a maximum of 20 characters per mw and a comma between them

    if (concatenated_mw_str == NULL) {
        fprintf(stderr, "Error in memory allocation.\n");
        exit(1);
    }

    // Initialize the string
    concatenated_mw_str[0] = '\0';

    // Concatenate each mw value to the string
    for (int i = 0; i < size; ++i) {
        char temp_str[20];
        snprintf(temp_str, sizeof(temp_str), "%f", array[i]);

        // Concatenate the current mw value to the string
        strcat(concatenated_mw_str, temp_str);

        // Add a comma between values (except for the last one)
        if (i < size - 1) {
            strcat(concatenated_mw_str, ",");
        }
    }

    return concatenated_mw_str;
}


/////////////////////////////////
char * scenario_to_dot(const struct Scenario * scenario) {
  size_t dot_buffer_size = UINT_MAX;
  char * dot_buffer = (char *) malloc(dot_buffer_size);
  if (dot_buffer == NULL) {
    fprintf(stderr, "Error in memory allocation.\n");
    exit(1);
  }
  
  // Initialize the buffer
    snprintf(dot_buffer, dot_buffer_size, "digraph Scenario {\n");

    // Timeline
    // OK // future duration problem %s car en int*. need a loop to print it.
    char * str_future_durations = string_timeline_future_durations(scenario->timeline.future_durations);
    snprintf(dot_buffer + strlen(dot_buffer), dot_buffer_size - strlen(dot_buffer),
                 "  node [shape=Mrecord, style=filled, fillcolor=bisque, fontname=courier];\n  \"timeline\" [label=\"{ Timeline | num-future-timesteps: %d | future-durations: [%s] }\"];\n", scenario->timeline.num_future_timesteps, str_future_durations);
    free(str_future_durations);

    // Links
    for (int l = 0; l < scenario->num_links; ++l) {
      snprintf(dot_buffer + strlen(dot_buffer), dot_buffer_size - strlen(dot_buffer),
                 "  node [shape=Mrecord, style=filled, fillcolor=orange, fontname=courier];\n  \"link_%s\" [label=\"{ Link %s }\"];\n", scenario->links[l].id, scenario->links[l].id);
    }

    // Plants
    // min and max powers problem %s car mw*. need to convert to string to use %s.
    
    for (int p = 0; p < scenario->num_plants; ++p) {
      char * str_min_powers = string_mw(scenario->plants[p].min_powers, sizeof(scenario->plants[p].min_powers));
      char * str_max_powers = string_mw(scenario->plants[p].max_powers, sizeof(scenario->plants[p].max_powers));
      snprintf(dot_buffer + strlen(dot_buffer), dot_buffer_size - strlen(dot_buffer),
                 "  node [shape=Mrecord, style=filled, fillcolor=salmon, fontname=courier];\n  \"plant_%s\" [label=\"{ Plant %s | min-powers: [%s] | max-powers: [%s] }\"];\n", scenario->plants[p].id, scenario->plants[p].id, str_min_powers, str_max_powers);
    free(str_min_powers);
    free(str_max_powers);
    }
    
    // Zones
    // expected-demands problem %s car mw*. need to convert to string to use %s or loop ?
    for (int z = 0; z < scenario->num_zones; ++z) {
      char * str_expected_demands = string_mw(scenario->zones[z].expected_demands, sizeof(scenario->zones[z].expected_demands));
      snprintf(dot_buffer + strlen(dot_buffer), dot_buffer_size - strlen(dot_buffer),
                 "  node [shape=Mrecord, style=filled, fillcolor=palegreen, fontname=courier];\n  \"zone_%s\" [label=\"{ Zone %s | expected-demands: [%s] }\"];\n", scenario->zones[z].id, scenario->zones[z].id, str_expected_demands);
      free(str_expected_demands);
    }
    
    // Links Plants to Zones (diamon arrowhead)
    // plants.zone is const struct zone* not char*.
    for (int p = 0; p < scenario->num_plants; ++p) {
      snprintf(dot_buffer + strlen(dot_buffer), dot_buffer_size - strlen(dot_buffer),
                 "  edge [arrowhead=odiamond]\n  \"plant_%s\" -> \"zone_%s\";\n", scenario->plants[p].id, scenario->plants[p].zone->id);
    }

    // Links Links to Zones (normal arrow)
    // link.source and link.target problem char* car they are const struct Zone*.
    for (int l = 0; l < scenario->num_links; ++l) {
      snprintf(dot_buffer + strlen(dot_buffer), dot_buffer_size - strlen(dot_buffer),
                 "  \"zone_%s\" -> \"link_%s\";\n  \"link_%s\" -> \"zone_%s\";\n", scenario->links[l].source->id, scenario->links[l].id, scenario->links[l].id, scenario->links[l].target->id);
    }

    // Footer
    snprintf(dot_buffer + strlen(dot_buffer), dot_buffer_size - strlen(dot_buffer), "}\n");

    return dot_buffer;

}
