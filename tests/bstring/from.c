#include "../../cstring.h"
#include <assert.h>

int main(void) {
	// NULL
	bstring str = bstring_from(NULL);
	assert(str.size == 0);
	assert(str.data[0] == '\0');

	// Empty string
	str = bstring_from("");
	assert(str.size == 0);
	assert(str.data[0] == '\0');

	// Regular string
	const char* text = "hello";
	str = bstring_from(text);
	assert(str.size == 5);
	for (size_t i = 0; i < strlen(text); i++)
		assert(str.data[i] == text[i]);

	// Null terminator in the middle
	str = bstring_from("hell\0o");
	assert(str.size == 4);
	assert(strlen(str.data) == 4);
}
