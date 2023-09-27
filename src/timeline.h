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
struct Timeline* timeline_create(unsigned int num_future_timesteps,
                                 const int* future_durations);

/**
 * Copies a timeline
 *
 * @param timeline  The timeline to copy
 * @return          The copy
 */
struct Timeline* timeline_copy(const struct Timeline* timeline);

// Destruction
// -----------

/**
 * Deletes a timeline
 *
 * @param timeline  The timeline to delete
 */
void timeline_delete(struct Timeline** timeline);

// Accessors
// ---------

/**
 * Prints a timeline to stdout
 *
 * @param timeline  The timeline to print
 */
void timeline_print(const struct Timeline* timeline);

#endif
