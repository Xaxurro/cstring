#include "../../cstring.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
	// Correct Usage
	bstring builder = bstring_from("Hello");
	vstring new = vstring_from(" World!");
	assert(bstring_concat(&builder, &new) != CSTRING_ERROR_NOT_ENOUGH_SPACE);
	assert(builder.size == 12);
	assert(strlen(builder.data) == 12);

	// NULL
	builder = bstring_from("World!");
	new = vstring_from(" Hello!");
	assert(bstring_concat(NULL, NULL) == CSTRING_ERROR_NOT_ENOUGH_SPACE);
	assert(bstring_concat(&builder, NULL) == CSTRING_ERROR_NOT_ENOUGH_SPACE);
	assert(bstring_concat(NULL, &new) == CSTRING_ERROR_NOT_ENOUGH_SPACE);

	// Overflow
	builder = bstring_from("this text is very big                                                                                                                                                                                                                                         !");
	assert(builder.size == 255);

	new = vstring_from("this can't be added");
	assert(bstring_concat(&builder, &new) == CSTRING_ERROR_NOT_ENOUGH_SPACE);
	assert(builder.size == 255);
	assert(builder.data[254] == '!');
	assert(builder.data[255] == '\0');
}
