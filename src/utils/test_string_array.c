#include "string_array.h"

# include <tap.h>

// Main
int main () {
	struct StringArray sa;
	string_array_initialize(&sa);
	string_array_append(&sa, "a");
	string_array_append(&sa, "p");
	string_array_append(&sa, "p");
	string_array_append(&sa, "e");
	string_array_append(&sa, "n");
	string_array_append(&sa, "d");
	
	diag("Verify appended chars :");
	is(sa.strings[0],"a", "first appended char is ­\"a\"");
	is(sa.strings[2],"p", "third appended char is ­\"p\"");
	is(sa.strings[sa.size-1],"d", "last appended char is ­\"d\"");
	
	diag("Retrieving appended chars in the string :");
	printf("# ");
	for (unsigned int i = 0; i < sa.size; ++i)
		printf("%s ", sa.strings[i]);
		printf("\n");

	string_array_delete(&sa);
	done_testing();
}
