#include "../../cstring.h"
#include <assert.h>

int main(void) {
	//original[12] = !
	char* original_str = "Hello World!";
	bstring str = bstring_from(original_str);
	bstring copy = bstring_duplicate(&str);

	assert(str.size == copy.size);
	for (size_t i = 0; i < str.size; i++)
		assert(str.data[i] == copy.data[i]);

	//null pointer
	bstring empty_str = bstring_duplicate(NULL);
	assert(empty_str.size == 0);
	assert(empty_str.data[0] == '\0');
}
