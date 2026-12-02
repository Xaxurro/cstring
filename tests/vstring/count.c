#include "../../cstring.h"
#include <assert.h>

int main(void) {
	vstring a = vstring_from("hello");
	vstring b = vstring_from("l");

	//Correct
	assert(vstring_count(&a, &b) == 2);

	//Larger `b`
	b = vstring_from("helloo");
	assert(vstring_count(&a, &b) == 0);

	//Not Found
	b = vstring_from("a");
	assert(vstring_count(&a, &b) == 0);

	//NULL
	assert(vstring_count(NULL, NULL) == 0);
	assert(vstring_count(&a, NULL) == 0);
	assert(vstring_count(NULL, &b) == 0);

}
