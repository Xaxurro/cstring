#include "../../cstring.h"
#include <assert.h>
int main(void) {
	// Correct usage
	char* text = "hello";
	vstring str = vstring_from(text);
	assert(vstring_equals(&str, text, strlen(text)));

	// Different text
	text = "hell";
	assert(!vstring_equals(&str, text, strlen(text)));

	// Null Terminator in the middle
	text = "hell\0o";
	assert(!vstring_equals(&str, text, strlen(text)));

	// Different `str` size
	str.size = 4;
	assert(vstring_equals(&str, text, strlen(text)));

	// NULL
	assert(!vstring_equals(NULL, text, strlen(text)));
	assert(vstring_equals(NULL, NULL, 0));
	assert(vstring_equals(NULL, "", strlen("")));
}
