#include "../../cstring.h"
#include <stdio.h>
#include <assert.h>

int main(void) {
	vstring str_original = vstring_from("Hello World!");
	vstring str_match = vstring_from("World!");
	vstring str_no_match = vstring_from("Hello");
	vstring str_empty = vstring_from("");

	// Empty String
	assert(vstring_has_suffix(&str_original, &str_empty));
	assert(!vstring_has_suffix(&str_empty, &str_original));

	// Match
	assert(vstring_has_suffix(&str_original, &str_match));

	// No Match
	assert(!vstring_has_suffix(&str_original, &str_no_match));

	// NULL
	assert(vstring_has_suffix(NULL, NULL));
	assert(vstring_has_suffix(&str_original, NULL));
	assert(!vstring_has_suffix(NULL, &str_match));
}
