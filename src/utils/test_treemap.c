#include "treemap.h"

#include <tap.h>

// Main
// ----
int main() {
  struct Treemap t;
  treemap_initialize(&t);
  diag("Initializing a treemap with three pairs of key-value:");
  diag("  \"alpha\": 1.0");
  diag("  \"gamma\": 3.0");
  diag("  \"beta\": 2.0");
  treemap_set(&t, "alpha", 1.0);
  treemap_set(&t, "gamma", 3.0);
  treemap_set(&t, "beta", 2.0);
  cmp_ok(treemap_get(&t, "alpha"), "==", 1.0, "treemap_get(alpha) == 1.0");
  cmp_ok(treemap_get(&t, "beta"), "==", 2.0, "treemap_get(beta) == 2.0");
  cmp_ok(treemap_get(&t, "gamma"), "==", 3.0, "treemap_get(gamma) == 3.0");
  diag("Changing value of \"alpha\" to 4.0");
  treemap_set(&t, "alpha", 4.0);
  cmp_ok(treemap_get(&t, "alpha"), "==", 4.0, "treemap_get(alpha) == 4.0");
  ok(treemap_are_equal(&t, &t), "a treemap is equal to itself");
  struct KVArray kva;
  treemap_compute_key_value_pairs(&t, &kva);
  diag("Retrieving the key-value pairs"); 
  for (int i = 0; i < kva.num_pairs; ++i)
    printf("#  \"%s\": %f\n", kva.pairs[i].key, kva.pairs[i].value);
  kvarray_free(&kva);
  treemap_delete(&t);
  done_testing();
}
