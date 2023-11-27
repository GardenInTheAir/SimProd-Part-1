#include "treemap.h"

#include <tap.h>

// Main
// ----
int main() {
  struct Treemap t;
  treemap_initialize(&t);

  diag("Verify treemap initialization :");
  ok(t.root == NULL, "Initialized treemap has a NULL root");
  ok(t.num_entries == 0, "Initialized treemap number of entries is 0");
  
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
  
  diag("Test treemap_has_key :");
  cmp_ok(treemap_has_key(&t, "beta"), "==", true, "treemap_has_key(beta) == True");
  cmp_ok(treemap_has_key(&t, "autre"), "==", false, "treemap_has_key(autre) == False");
  
  diag("Changing value of \"alpha\" to 4.0");
  treemap_set(&t, "alpha", 4.0);
  cmp_ok(treemap_get(&t, "alpha"), "==", 4.0, "treemap_get(alpha) == 4.0");
  ok(treemap_are_equal(&t, &t), "a treemap is equal to itself");
  
  diag("Print the treemap :");
  treemap_print(&t);
  struct StringArray sa;
  treemap_compute_keys(&t, &sa);
  
  diag("Retrieving the treemap's keys"); 
  printf("# ");
  for (unsigned int i = 0; i < sa.size; ++i)
    printf("%s ", sa.strings[i]);
    printf("\n");

  string_array_delete(&sa);
  treemap_delete(&t);
  done_testing();
}
