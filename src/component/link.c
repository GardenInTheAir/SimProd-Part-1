#include "link.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "zone.h"

// Creation
// --------

void link_initialize(struct Link* link,
                     const char* id,
                     const struct Zone* source,
                     const struct Zone* target) {
  strncpy(link->id, id, ID_MAX_LENGTH);
  link->source = source;
  link->target = target;
}

// Destruction
// -----------

void link_free(struct Link* link) {
}

// Accessors
// ---------

bool link_are_equal(const struct Link* link1, const struct Link* link2) {
  if (strcmp(link1->id, link2->id) != 0)
    return false;
  if (!zone_are_equal(link1->source, link2->source))
    return false;
  if (!zone_are_equal(link1->target, link2->target))
    return false;
  return true;
}

void link_print(const struct Link* link) {
  printf("A link with identifier \"%s\"\n", link->id);
  printf("  Source zone: %s\n", link->source->id);
  printf("  Target zone: %s\n", link->target->id);
}

// JSON serialization
// ------------------

json_t* link_to_json(const struct Link* link) {
  return json_pack("{s:s,s:s,s:s}",
                   "id", link->id,
                   "source", link->source->id,
                   "target", link->target->id);
}
