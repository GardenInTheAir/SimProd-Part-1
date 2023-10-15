#include <stdio.h>

#include "component/link.h"
#include "component/zone.h"
#include "scenario.h"
#include "timeline.h"
#include "unit.h"

#define USAGE "NAME\n\
    simprod - simulate the energy production and transport through a network\n\
\n\
SYNOPSIS\n\
    simprod\n\
\n\
DESCRIPTION\n\
    Without argument, shows this help\n"

int main(int argc, char* argv[]) {
  printf(USAGE);
  return 0;
}
