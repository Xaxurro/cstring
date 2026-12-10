#include "../../cstring.h"
#include <stdio.h>
#include <assert.h>

int main(void) {
	//				     0123456789012345678 = size: 19
	vstring str_original = vstring_from(" Hello World Hello!");
	vstring str_match = vstring_from("Hello");
	vstring str_no_match = vstring_from("World!");
	vstring str_empty = vstring_from("");

	// Match at start 0
	assert(vstring_find_first_after(&str_original, &str_match, 0) == 1);

	// Match at start 1
	assert(vstring_find_first_after(&str_original, &str_match, 10) == 13);

	// No Match
	assert(vstring_find_first_after(&str_original, &str_no_match, 0) == CSTRING_ERROR_NOT_FOUND);

	// Empty String
	assert(vstring_find_first_after(&str_original, &str_empty, 0) == CSTRING_ERROR_EMPTY);
	assert(vstring_find_first_after(&str_empty, &str_original, 0) == CSTRING_ERROR_EMPTY);

	// NULL
	assert(vstring_find_first_after(NULL, NULL, 0) == CSTRING_ERROR_EMPTY);
	assert(vstring_find_first_after(&str_original, NULL, 0) == CSTRING_ERROR_EMPTY);
	assert(vstring_find_first_after(NULL, &str_match, 0) == CSTRING_ERROR_EMPTY);
}
