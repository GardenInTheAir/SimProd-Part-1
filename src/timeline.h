#ifndef TIMELINE_H
#define TIMELINE_H

// Type
// ----

struct Timeline {
  // The number of future timesteps
  unsigned int num_future_timesteps;
  // The future timesteps durations in minutes
  int* future_durations;
};

// Creation
// --------

/**
 * Creates a timeline
 *
 * @param num_future_timesteps  The number of future timesteps
 * @param future_durations      The duration of each future timesteps
 * @return                      The resulting timeline
 */
struct Timeline* create_timeline(unsigned int num_future_timesteps,
                                 const int* future_durations);

// Destruction
// -----------

/**
 * Deletes a given timeline
 *
 * @param timeline  The timeline to delete
 */
void delete_timeline(struct Timeline** timeline);

// Accessors
// ---------

/**
 * Prints a timeline to stdout
 *
 * @param timeline  The timeline to print
 */
void print_timeline(const struct Timeline* timeline);

#endif
