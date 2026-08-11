#include "../../cstring.h"
#include <assert.h>

int main(void) {
	assert(!bstring_is_full(0));
	assert(bstring_is_full(-1));
	assert(bstring_is_full(256));
	assert(!bstring_is_full(255));
}
