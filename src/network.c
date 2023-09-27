#include "network.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "timeline.h"

// Creation
// --------

struct Network* create_network(const struct Timeline* timeline,
                               const mw* expected_demands) {
  struct Network* network = malloc(sizeof(struct Network));
  network->timeline = timeline;
  network->expected_demands = malloc(sizeof(mw));
  memcpy(network->expected_demands,
         expected_demands,
         timeline->num_future_timesteps * sizeof(mw));
  return network;
}

// Destruction
// -----------

void delete_network(struct Network** network) {
  free((*network)->expected_demands);
  free(*network);
  *network = NULL;
}

// Accessors
// ---------

void print_network(const struct Network* network) {
  printf("A network\n");
  printf("  Expected demands: ");
  for (int t = 0; t < network->timeline->num_future_timesteps; ++t) {
    if (t > 0) printf(", ");
    printf("%f", network->expected_demands[t]);
  }
  printf("\n");
}
