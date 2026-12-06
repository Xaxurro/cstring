// CString.h
// This header is a general purpose util header to use strings without allocating memory on the heap
// Official Repo: https://github.com/Xaxurro/cstring
// check it out to report bugs, or to see examples under `tests/`

#define CSTRING_VERSION "v0.1"

#pragma once
#include <string.h>

// Stands for "VString Format", used in printf to print a `vstring`, example: printf(VSF, (int)vstring->size, vstring->data)
#define VSF				"%.*s"
#define VSTRING_EMPTY			(vstring) { .data = "", .size = 0 }
#define BSTRING_EMPTY			(bstring) { .data = "", .size = 0 }
#define CSTRING_ERROR_NOT_FOUND		((size_t) - 1)
#define CSTRING_ERROR_NOT_ENOUGH_SPACE	1

//@struct vstring
//@desc string in memory self aware of it's size through `size`, should only be modifiable through `vstring_*` functions
typedef struct {
	const char* data;
	size_t size;
} vstring;

//@const BSTRING_SIZE 
//@desc Max size of a `bstring`
#define CSTRING_BSTRING_SIZE 256

//@struct bstring
//@desc helper struct to manipulate string data
typedef struct {
	char data[CSTRING_BSTRING_SIZE];
	size_t size;
} bstring;

//@function vstring_from
//@type HELPER
//@desc takes char* string and transforms it into a `vstring`
static inline vstring vstring_from(const char* str) {
	if (str == NULL) return VSTRING_EMPTY;
	return (vstring) {
		.data = str,
		.size = strlen(str),
	};
}

//@function vstring_compare
//@type HELPER
//@desc compares `a` and `b` to see which is larger
//@return 0 both are completly equal
//@return 1 `a` is larger
//@return 2 `b` is larger
static inline size_t vstring_compare(const vstring* a, const vstring* b) {
	if (a == NULL && b == NULL) return 0;
	if (b == NULL) return 1;
	if (a == NULL) return 2;
	if (a->size != b->size)
		return a->size > b->size ? 1 : 2;
	for (size_t i = 0; i < a->size; i++)
		if (a->data[i] != b->data[i])
			return a->data[i] > b->data[i] ? 1 : 2;
	return 0;
}

//@function vstring_equals
//@type HELPER
//@desc compares if `str` and `cstr` are exactly equal
static inline bool vstring_equals(const vstring* str, const char* cstr) {
	if (str == NULL && (cstr == NULL || cstr[0] == '\0')) return true;
	if (str == NULL || (cstr == NULL || cstr[0] == '\0')) return false;
	if (str->size != strlen(cstr)) return false;
	for (size_t i = 0; i < str->size; i++)
		if (cstr[i] != str->data[i]) return false;
	return true;
}

//@function vstring_get_char
//@type HELPER
//@return character in `str` at position `i`
static inline char vstring_get_char(const vstring* str, const size_t i) {
	if (str == NULL) return '\0';
	if (i >= str->size) return '\0';
	return str->data[i];
}

//@function vstring_count
//@type HELPER
//@return count of `search` within `str`
//@return 0 if search.size > str.size
static inline size_t vstring_count(const vstring* str, const vstring* search) {
	if (str == NULL || str->size == 0) return 0;
	if (search == NULL || search->size == 0) return 0;
	if (search->size > str->size) return 0;
	size_t count = 0;
	for (size_t i = 0; i < str->size; i++) {
		if (vstring_get_char(str, i) == vstring_get_char(search, 0)) {
			bool found = true;
			if (search->size > 1) for (size_t j = 1; j < search->size; j++)
				if (vstring_get_char(str, i+j) != vstring_get_char(search, j))
					found = false;
			if (found) count++;
		}
	}
	return count;
}

//@func vstring_remove_left
//@description removes `size` characters from the left of `str`, if can't trim it does nothing
static inline void vstring_remove_left(vstring* str, size_t size) {
	if (str == NULL) return;
	if (size > str->size) size = str->size;
	if (str->size == 0) return;
	str->size -= size;
	str->data += size;
}

//@func vstring_remove_right
//@description removes `size` characters from the right of `str`, if can't trim it does nothing
static inline void vstring_remove_right(vstring* str, size_t size) {
	if (str == NULL) return;
	if (size > str->size) size = str->size;
	if (str->size == 0) return;
	str->size -= size;
}

//@func vstring_duplicate
//@description creates a copy of `str` in the same address
static inline vstring vstring_duplicate(const vstring* str) {
	if (str == NULL) return VSTRING_EMPTY;
	if (str->size == 0) return VSTRING_EMPTY;
	return (vstring) {
		.data = str->data,
		.size = str->size
	};
}

//@func vstring_copy_left
//@description Creates a new `vstring` on the same address with a new independent size
static inline vstring vstring_copy_left(const vstring* str, size_t size) {
	if (str == NULL) return VSTRING_EMPTY;
	if (size > str->size) size = str->size;
	if (str->size == 0 || size == 0) return VSTRING_EMPTY;
	return (vstring) {
		.data = str->data,
		.size = size
	};
}

//@func vstring_copy_right
//@description Creates a new `vstring` on the same address with a new independent size the begins at the right of `str`
static inline vstring vstring_copy_right(const vstring* str, size_t size) {
	if (str == NULL) return VSTRING_EMPTY;
	if (size > str->size) size = str->size;
	if (str->size == 0 || size == 0) return VSTRING_EMPTY;
	return (vstring) {
		.data = str->data + str->size - size,
		.size = size
	};
}

//@func vstring_copy_left
//@description Creates a new `vstring` on the same address with a new independent size the begins at `start` and with `size` size
//@return `VSTRING_EMPTY` `str->size` or `size` == 0, also if `start` == `str->size`
static inline vstring vstring_copy_after(const vstring* str, size_t start, size_t size) {
	if (str == NULL) return VSTRING_EMPTY;
	if (str->size == 0 || size == 0 || start >= str->size) return VSTRING_EMPTY;
	if (start + size > str->size) size = str->size - start;
	return (vstring) {
		.data = str->data + start,
		.size = size
	};
}

//@func vstring_has_prefix
//@desc checks if `str` starts with `prefix`, doesn't considers \0 a character and NULL as ""
//@return `true` if match
//@return `false` if mismatch
static inline bool vstring_has_prefix(const vstring* str, const vstring* prefix) {
	if (prefix == NULL || prefix->size == 0) return true;
	if (str == NULL || str->size == 0) return false;
	if (prefix->size > str->size) return false;
	for (size_t i = 0; i < prefix->size; i++)
		if (str->data[i] != prefix->data[i])
			return false;
	return true;
}

//@func vstring_has_suffix
//@desc checks if `str` ends with `suffix`, doesn't considers \0 a character and NULL as ""
//@return `true` if match
//@return `false` if mismatch
static inline bool vstring_has_suffix(const vstring* str, const vstring* suffix) {
	if (suffix == NULL || suffix->size == 0) return true;
	if (str == NULL || str->size == 0) return false;
	if (suffix->size > str->size) return false;
	for (size_t i = 0; i < suffix->size; i++)
		if (str->data[str->size - suffix->size + i] != suffix->data[i])
			return false;
	return true;
}

//@func vstring_find_first
//@return position of the first ocurrence of `search` inside of `str`
//@return `CSTRING_ERROR_NOT_FOUND` if can't find it
static inline size_t vstring_find_first(const vstring* str, const vstring* search) {
	if (search == NULL || search->size == 0) return 0;
	if (str == NULL || str->size == 0) return CSTRING_ERROR_NOT_FOUND;
	if (search->size > str->size) return CSTRING_ERROR_NOT_FOUND;
	for (size_t i = 0; i < str->size; i++) {
		if (str->data[i] == search->data[0]) {
			if (search->size == 1) return i;
			bool is_valid = true;
			for (size_t search_i = 0; search_i < search->size; search_i++) 
				if (str->data[i + search_i] != search->data[search_i]) {
					is_valid = false;
					break;
				}
			if (is_valid) return i;
		}
	}
	return CSTRING_ERROR_NOT_FOUND;
}

//@func vstring_find_first_after
//@return position of the first ocurrence of `search` inside of `str` after `after` characters (Inclusive)
//@return `CSTRING_ERROR_NOT_FOUND` if can't find it
static inline size_t vstring_find_first_after(const vstring* str, const vstring* search, size_t after) {
	if (str == NULL || str->size == 0) return CSTRING_ERROR_NOT_FOUND;
	if (search == NULL || search->size == 0) return 0;
	if (search->size > str->size) return CSTRING_ERROR_NOT_FOUND;
	if (after >= str->size) return CSTRING_ERROR_NOT_FOUND;
	for (size_t i = after; i < str->size; i++) {
		if (str->data[i] == search->data[0]) {
			if (search->size == 1) return i;
			bool is_valid = true;
			for (size_t search_i = 0; search_i < search->size; search_i++) 
				if (str->data[i + search_i] != search->data[search_i]) {
					is_valid = false;
					break;
				}
			if (is_valid) return i;
		}
	}
	return CSTRING_ERROR_NOT_FOUND;
}

//@func vstring_split
//@desc Stores splitted chunks of `str` on `output`
//@arg delimeter: Delimeter to split `str`
//@arg output: Array where the splitted strings are stored
//@arg output_items: Size of `output`
//@return exit code
//@return 1 if delimeter.size > str.size
static inline size_t vstring_split(const vstring* str, const vstring* delimeter, vstring* output, size_t output_items) {
	if (delimeter == NULL || delimeter->size == 0) return 1;
	if (str == NULL || str->size == 0) return 1;
	if (output == NULL) return 1;
	if (output_items == 0) return 1;
	if (delimeter->size >= str->size) {
		output[0] = vstring_duplicate(str);
		return 0;
	}
	vstring str_copy = vstring_duplicate(str);
	size_t output_index = 0;
	size_t finish = 0;
	while (finish != CSTRING_ERROR_NOT_FOUND && output_index < output_items) {
		finish = vstring_find_first(&str_copy, delimeter);
		if (finish == CSTRING_ERROR_NOT_FOUND) continue;
		if (finish == 0) {
			vstring_remove_left(&str_copy, delimeter->size);
			continue;
		}
		output[output_index] = vstring_copy_left(&str_copy, finish);
		vstring_remove_left(&str_copy, finish + delimeter->size);
		output_index++;
	}
	if (output_index == output_items - 1)
		output[output_index] = vstring_copy_left(&str_copy, str_copy.size);
	return 0;
}

//@func bstring_is_full
//@return if `size` *would* overflow the `CSTRING_BSTRING_SIZE` constant
static inline bool bstring_is_full(const size_t size) {
	return size >= CSTRING_BSTRING_SIZE;
}

//@func bstring_from
//@desc preffered method to init `bstring`
//@return new `bstring` struct
static inline bstring bstring_from(const char* str) {
	if (str == NULL) return BSTRING_EMPTY;
	if (bstring_is_full(strlen(str))) return BSTRING_EMPTY;
	bstring builder = { .size = strlen(str) };
	strncat(builder.data, str, builder.size);
	return builder;
}

//@func bstring_duplicate
//@description creates a copy of `str` with `str.size` characters 
static inline bstring bstring_duplicate(bstring* builder) {
	if (builder == NULL) return BSTRING_EMPTY;
	if (builder->size == 0) return BSTRING_EMPTY;
	bstring new_builder;
	new_builder.size = builder->size;
	strncpy(new_builder.data, builder->data, builder->size);
	new_builder.data[builder->size] = '\0';
	return new_builder;
}

//@func bstring_concat
//@desc copies `str` data into `builder`
//@return error code `CSTRING_ERROR_NOT_ENOUGH_SPACE`
static inline char bstring_concat(bstring* builder, const vstring* str) {
	if (builder == NULL) return CSTRING_ERROR_NOT_ENOUGH_SPACE;
	if (str == NULL) return CSTRING_ERROR_NOT_ENOUGH_SPACE;
	if (bstring_is_full(builder->size + str->size)) return CSTRING_ERROR_NOT_ENOUGH_SPACE;
	strncat(builder->data, str->data, str->size);
	builder->size += str->size;
	return 0;
}

//@func bstring_join
//@param str: array of `vstring`s
//@param str_count: array `str` count
//@param separator: `vstring` to put in the middle of `str` value
//@desc copies `str` data into `builder`
//@return error code `CSTRING_ERROR_NOT_ENOUGH_SPACE`
static inline char bstring_join(bstring* builder, const vstring str[], const size_t str_count, const vstring* separator) {
	for (size_t i = 0; i < str_count; i++) {
		if (i != 0) bstring_concat(builder, separator);
		bstring_concat(builder, &str[i]);
	}
	return 0;
}
