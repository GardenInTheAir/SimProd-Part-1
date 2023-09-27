#ifndef LINK_H
#define LINK_H

#include "constants.h"
#include "unit.h"

// Type
// ----

struct Link {
  // The identifier of the link
  char id[ID_MAX_LENGTH + 1];
  // The reference timeline
  const struct Timeline* timeline;
  // The source zone of the link
  const struct Zone* source;
  // The target zone of the link
  const struct Zone* target;
};

// Creation
// --------

/**
 * Creates a link
 *
 * @param id        The identifier of the link
 * @param timeline  The reference timeline of the link
 * @param source    The source zone of the link
 * @param target    The source zone of the link
 * @return          The resulting link
 */
struct Link* link_create(const char* id,
                         const struct Timeline* timeline,
                         const struct Zone* source,
                         const struct Zone* target);

// Destruction
// -----------

/**
 * Deletes a link
 *
 * @param link  The link to delete
 */
void link_delete(struct Link** link);

// Accessors
// ---------

/**
 * Prints a link to stdout
 *
 * @param link  The link to print
 */
void link_print(const struct Link* link);

#endif
