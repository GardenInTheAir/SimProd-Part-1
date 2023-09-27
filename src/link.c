#include "link.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "zone.h"

// Creation
// --------

struct Link* link_create(const char* id,
                         const struct Timeline* timeline,
                         const struct Zone* source,
                         const struct Zone* target) {
  struct Link* link = malloc(sizeof(struct Link));
  strncpy(link->id, id, ID_MAX_LENGTH);
  link->timeline = timeline;
  link->source = source;
  link->target = target;
  return link;
}

// Destruction
// -----------

void link_delete(struct Link** link) {
  free(*link);
  *link = NULL;
}

// Accessors
// ---------

void link_print(const struct Link* link) {
  printf("A link with identifier \"%s\"\n", link->id);
  printf("  Source zone: %s\n", link->source->id);
  printf("  Target zone: %s\n", link->target->id);
}
