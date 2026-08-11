#include "cstring.h"
#include <stdio.h>

int main (void) {
	vstring suite = vstring_from("bstring/");
	bstring path = bstring_from("tests/");
	bstring_concat(&path, &suite);
	bstring full_path = bstring_duplicate(&path);
	vstring tests[] = {
		vstring_from("join"),
		vstring_from("duplicate"),
		vstring_from("concat"),
		vstring_from("join")
	};
	vstring extension = vstring_from(".c");
	for (size_t i = 0; i < 4; i++) {
		vstring test = tests[i];
		bstring test_path = bstring_duplicate(&full_path);
		bstring_concat(&test_path, &test);
		bstring_concat(&test_path, &extension);
		printf("\n%s", test_path.data);
	}
}
