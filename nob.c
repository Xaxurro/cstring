#define NOB_IMPLEMENTATION
#define NOB_NO_ECHO

#include "nob.h"
#include "cstring.h"

#define BUILD_DIR "build/"
#define TESTS_DIR "tests/"

#define SUITES_COUNT 2
#define VSTRING "vstring/"
#define BSTRING "bstring/"

bool file_has_extension(const char* file) {
	vstring filename = vstring_from(file);
	vstring extension = vstring_from(".c");
	return vstring_has_suffix(&filename, &extension);
}
bool should_ignore_file(const char* file) {
	const vstring ignored_files[] = {
		vstring_from("."),
		vstring_from("..")
	};
	for (size_t i = 0; i < sizeof(ignored_files) / sizeof(vstring); i++)
		if (vstring_equals(&ignored_files[i], file)) return true;
	return false;
}

void build_tests_for_suite(const char* suite) {
	vstring suite_vstring = vstring_from(suite);

	bstring test_dir = bstring_from(TESTS_DIR);
	bstring_concat(&test_dir, &suite_vstring);
	if (!nob_mkdir_if_not_exists(test_dir.data)) {
		printf("\nERROR WHEN CREATING DIRECTORY '%s'", test_dir.data);
		return;
	}

	bstring build_dir = bstring_from(BUILD_DIR);
	bstring_concat(&build_dir, &suite_vstring);
	if (!nob_mkdir_if_not_exists(build_dir.data)) {
		printf("\nERROR WHEN CREATING DIRECTORY '%s'", build_dir.data);
		return;
	}

	Nob_File_Paths tests = {0};
	nob_read_entire_dir(test_dir.data, &tests);
	Nob_Cmd cmd = {0};

	for (size_t i = 0; i < tests.count; i++) {
		if (should_ignore_file(tests.items[i])) continue;
		vstring path = vstring_from(tests.items[i]);

		bstring test_path = bstring_duplicate(&test_dir);
		bstring_concat(&test_path, &path);

		bstring build_path = bstring_duplicate(&build_dir);

		//removing .c extension
		vstring_remove_right(&path, 2);
		bstring_concat(&build_path, &path);

		printf("\nbuilding test '%s' at %s", path.data, build_path.data);

		nob_cmd_append(&cmd, "clang", "-g", "-std=c23", "-Wall", "-Wextra", "-o", build_path.data, test_path.data);
		if (!nob_cmd_run(&cmd))
			printf("\nERROR WHEN COMPILING %s", test_path.data);
	}
}

char build_all_tests() {
	if (!nob_mkdir_if_not_exists(TESTS_DIR)) return 1;
	if (!nob_mkdir_if_not_exists(BUILD_DIR)) return 1;

	for (size_t i = 0; i < SUITES_COUNT; i++) {
		build_tests_for_suite(VSTRING);
		build_tests_for_suite(BSTRING);
	}

	return 0;
}

char run_tests(const char* suite) {
	vstring suite_vstring = vstring_from(suite);
	bstring build_path = bstring_from(BUILD_DIR);
	bstring_concat(&build_path, &suite_vstring);

	if (!nob_mkdir_if_not_exists(build_path.data)) return 1;

	Nob_File_Paths tests = {0};

	nob_read_entire_dir(build_path.data, &tests);

	Nob_Cmd cmd = {0};

	for (size_t i = 0; i < tests.count; i++) {
		if (should_ignore_file(tests.items[i])) continue;

		vstring test = vstring_from(tests.items[i]);

		bstring test_path = bstring_duplicate(&build_path);
		bstring_concat(&test_path, &test);

		printf("\nrunning %s", test_path.data);

		nob_cmd_append(&cmd, test_path.data);
		if (!nob_cmd_run(&cmd)) return 1;
	}
	return 0;
}

char run_all_tests() {
	const char* suites[] = {
		VSTRING,
		BSTRING
	};
	
	for (size_t i = 0; i < 2; i++)
		run_tests(suites[i]);
	return 0;
}

char scratchpad() {
	Nob_Cmd cmd = {0};
	nob_cmd_append(&cmd, "clang", "-g", "-lm", "-std=c23", "-Wall", "-Wextra", "-o", "scratchpad", "scratchpad.c");
	if (!nob_cmd_run(&cmd)) return 1;
	return 0;
}

int main(int argc, char **argv) {
	NOB_GO_REBUILD_URSELF(argc, argv);
	if (!nob_mkdir_if_not_exists(BUILD_DIR)) return 1;
	printf("\n---Building Tests---");
	build_all_tests();
	printf("\n");
	printf("\n---Running Tests---");
	run_all_tests();
	//scratchpad();
	return 0;
}
