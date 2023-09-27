#ifndef NETWORK_H
#define NETWORK_H

#include "unit.h"

// Type
// ----

struct Network {
  // The reference timeline
  const struct Timeline* timeline;
  // The expected demand for each timestep
  mw* expected_demands;
};

// Creation
// --------

/**
 * Creates a network
 *
 * @param timeline          The reference timeline
 * @param expected_demands  The expected demand for each time step
 * @return                  The resulting network
 */
struct Network* create_network(const struct Timeline* timeline,
                               const mw* expected_demands);

// Destruction
// -----------

/**
 * Deletes a network
 *
 * @param network  The network to delete
 */
void delete_network(struct Network** network);

// Accessors
// ---------

/**
 * Prints a network to stdout
 *
 * @param network  The network to print
 */
void print_network(const struct Network* network);

#endif
