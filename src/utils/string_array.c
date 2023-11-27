#include "string_array.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// Initialization
// --------------

void string_array_initialize(struct StringArray* sa) {
  sa->strings = malloc(sizeof(char*));
  if (sa->strings == NULL) {
    	fprintf(stderr, "Error in memory allocation.\n");
    	exit(EXIT_FAILURE);
  }
  sa->size = 0;
  sa->capacity = 1;
}

// Destruction
// -----------

void string_array_delete(struct StringArray* sa) {
  for (unsigned int i = 0; i < sa->size; i++) {
    free(sa->strings[i]);
  }
  free(sa->strings);
}

// Modifiers
// ---------

void string_array_append(struct StringArray* sa, const char* s) {
  if (sa->capacity == sa->size) {
    sa->capacity *= 2;
    sa->strings = realloc(sa->strings, sa->capacity * sizeof(sizeof(char*)));
    if (sa->strings == NULL) {
    	fprintf(stderr, "Error in memory allocation.\n");
    	exit(EXIT_FAILURE);
    }
  }
  sa->strings[sa->size] = strdup(s);
  if (sa->strings[sa->size] == NULL) {
  	fprintf(stderr, "Error in memory allocation.\n");
  	exit(EXIT_FAILURE);
  }
  ++sa->size;
}
