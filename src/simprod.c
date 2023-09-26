#include <stdio.h>

#include "timeline.h"

int main(void) {
  struct Timeline* timeline = create_timeline(0, NULL);
  print_timeline(timeline);
  return 0;
}
