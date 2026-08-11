#include "../../cstring.h"
#include <stdio.h>
#include <assert.h>

int main(void) {
	//				     0123456
	vstring str_original = vstring_from("Hello World!");
	vstring str_match = vstring_from("World!");
	vstring str_no_match = vstring_from("World!!!!!!!!");
	vstring str_empty = vstring_from("");

	// Match
	assert(vstring_find_first(&str_original, &str_match) == 6);

	// No Match
	assert(vstring_find_first(&str_original, &str_no_match) == CSTRING_ERROR_NOT_FOUND);

	// Empty String
	assert(vstring_find_first(&str_original, &str_empty) == 0);
	assert(vstring_find_first(&str_empty, &str_original) == CSTRING_ERROR_NOT_FOUND);

	// NULL
	assert(vstring_find_first(NULL, NULL) == 0);
	assert(vstring_find_first(&str_original, NULL) == 0);
	assert(vstring_find_first(NULL, &str_match) == CSTRING_ERROR_NOT_FOUND);
}
