#include "link.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "zone.h"

// Creation
// --------

void link_initialize(struct Link* link,
                     const char* id,
                     const struct Timeline* timeline,
                     const struct Zone* source,
                     const struct Zone* target) {
  strncpy(link->id, id, ID_MAX_LENGTH);
  link->timeline = timeline;
  link->source = source;
  link->target = target;
}

// Destruction
// -----------

void link_free(struct Link* link) {
  free(link);
}

// Accessors
// ---------

void link_print(const struct Link* link) {
  printf("A link with identifier \"%s\"\n", link->id);
  printf("  Source zone: %s\n", link->source->id);
  printf("  Target zone: %s\n", link->target->id);
}
