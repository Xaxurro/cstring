#include "../../cstring.h"
#include <stdio.h>
#include <assert.h>

int main(void) {
	vstring str = vstring_from("Hi! How are you?");
	vstring delimeter = vstring_from(" ");
	vstring output[4];
	vstring output_correct[4];
	output_correct[0] = vstring_from("Hi!");
	output_correct[1] = vstring_from("How");
	output_correct[2] = vstring_from("are");
	output_correct[3] = vstring_from("you?");

	// Match
	assert(vstring_split(&str, &delimeter, output, 4) == CSTRING_EXIT_SUCCESS);
	for (int i = 0; i < 4; i++)
		assert(vstring_compare(&output[i], &output_correct[i]) == 0);

	// Starting Match
	str = vstring_from("  Hello! Morning!");
	delimeter = vstring_from(" ");
	output_correct[0] = vstring_from("Hello!");
	output_correct[1] = vstring_from("Morning!");
	assert(vstring_split(&str, &delimeter, output, 2) == CSTRING_EXIT_SUCCESS);
	for (int i = 0; i < 2; i++)
		assert(vstring_compare(&output[i], &output_correct[i]) == 0);

	// Inbetween Match
	str = vstring_from("Sup,   Dude! Nice  Shirt!");
	delimeter = vstring_from(" ");
	output_correct[0] = vstring_from("Sup,");
	output_correct[1] = vstring_from("Dude!");
	output_correct[2] = vstring_from("Nice");
	output_correct[3] = vstring_from("Shirt!");
	assert(vstring_split(&str, &delimeter, output, 4) == CSTRING_EXIT_SUCCESS);
	for (int i = 0; i < 4; i++)
		assert(vstring_compare(&output[i], &output_correct[i]) == 0);

	// Ending Match
	str = vstring_from("Goodbye! See you later!  ");
	delimeter = vstring_from(" ");
	output_correct[0] = vstring_from("Goodbye!");
	output_correct[1] = vstring_from("See");
	output_correct[2] = vstring_from("you");
	output_correct[3] = vstring_from("later!");
	assert(vstring_split(&str, &delimeter, output, 4) == CSTRING_EXIT_SUCCESS);
	for (int i = 0; i < 4; i++)
		assert(vstring_compare(&output[i], &output_correct[i]) == 0);

	// Starting & Ending Match
	str = vstring_from(" Huh? Who are you? ");
	delimeter = vstring_from(" ");
	output_correct[0] = vstring_from("Huh?");
	output_correct[1] = vstring_from("Who");
	output_correct[2] = vstring_from("are");
	output_correct[3] = vstring_from("you?");
	assert(vstring_split(&str, &delimeter, output, 4) == CSTRING_EXIT_SUCCESS);
	for (int i = 0; i < 4; i++)
		assert(vstring_compare(&output[i], &output_correct[i]) == 0);

	// Only content is match
	str = vstring_from("   ");
	delimeter = vstring_from(" ");
	output_correct[0] = vstring_from("");
	assert(vstring_split(&str, &delimeter, output, 1) == CSTRING_ERROR_EMPTY_OUTPUT);
	assert(vstring_compare(&output[0], &output_correct[0]) == 1);

	//Null
	assert(vstring_split(NULL, NULL,	NULL,	0) == CSTRING_ERROR_EMPTY);
	assert(vstring_split(&str, NULL,	NULL,	0) == CSTRING_ERROR_EMPTY);
	assert(vstring_split(NULL, &delimeter,	NULL,	0) == CSTRING_ERROR_EMPTY);
	assert(vstring_split(&str, &delimeter,	NULL,	0) == CSTRING_ERROR_ARRAY_NULL);
	assert(vstring_split(NULL, NULL,	output,	0) == CSTRING_ERROR_EMPTY);
	assert(vstring_split(&str, NULL,	output,	0) == CSTRING_ERROR_EMPTY);
	assert(vstring_split(NULL, &delimeter,	output,	0) == CSTRING_ERROR_EMPTY);
	assert(vstring_split(&str, &delimeter,	output,	0) == CSTRING_ERROR_ARRAY_FULL);
}
