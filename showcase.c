#include <stdint.h>
#include <stddef.h>
#include <float.h>
#include "stcunit.h"

TEST_UNIT(pass) {
    TEST_MARK("Will pass");
    TEST_RETURN
}

TEST_UNIT(fail) {
    TEST_MARK("Will fail");
    TEST_THROW_FAIL("a failure message");
    TEST_RETURN
}

TEST_UNIT(error) {
    TEST_MARK("Will error");
    TEST_THROW_ERROR("an error message");
    TEST_RETURN
}

TEST_UNIT(skip) {
    TEST_MARK("Will skip");
    TEST_THROW_SKIP("the test was skipped");
    TEST_RETURN
}

TEST_UNIT(assert) {
    TEST_MARK("Will assert, and fail");
    TEST_ASSERT(0 == 1, "expected 0, but got not-zero!");
    TEST_RETURN
}

TEST_UNIT(assert_with_formatting) {
    const int value = 1;
    const int expected = 0;
    TEST_MARK("Will assert, and fail (%d, %d)", value, expected);
    TEST_ASSERT(value == expected, "expected %d, but got %d!", expected, value);
    TEST_RETURN
}

TEST_UNIT(checkpoint) {
    TEST_MARK("Will test checkpoint, and fail");
    TEST_ASSERT(0.0 == 0.1, "should be zero");
    TEST_CHECKPOINT("any failures here?");
    TEST_ASSERT(0 == 0, "expected zero");
    TEST_ASSERT(0 == 1, "expected zero");

    TEST_ASSERT(1 == 1, "expected one");
    if (TEST_CHECKPOINT_FAILED()) {
        fprintf(stderr, "only assertions after the checkpoint are reported by TEST_CHECKPOINT_FAILED()\n");
        TEST_THROW_FAIL("problems detected; should not continue.");
    }
    // Below this line will not execute
    TEST_CHECKPOINT("how about here?");
    TEST_ASSERT(2 == 2, "expected two");
    TEST_RETURN
}

TEST_UNIT(redirect_capture_output_start_stop) {
    const char *filename = "save.txt";

    TEST_MARK("Will capture a string");
    TEST_CAPTURE_OUTPUT_START(filename);
    printf("test string\n");
    TEST_CAPTURE_OUTPUT_STOP();

    TEST_MARK("Will verify the string, and pass");
    struct stat st;
    TEST_ASSERT(stat(filename, &st) == 0, "%s should exist", filename);
    TEST_ASSERT(st.st_size != 0, "%s should not be empty");
    char *match = NULL;
    size_t match_lineno = 0;
    stcunit__file_contains(filename, "test string\n", 0, -1, &match, &match_lineno);
    TEST_ASSERT(match != NULL, "%s does not contain the test string");
    free(match);
    TEST_RETURN
}

TEST_UNIT(is_ansi_and_empty) {
    TEST_MARK("Will test empty and non-empty ANSI strings, and pass");
    const char *ansi_only = STCUNIT__TERM_COLOR_RESET STCUNIT__TERM_COLOR_WHITE "" STCUNIT__TERM_COLOR_RESET;
    const char *ansi_hello = STCUNIT__TERM_COLOR_RESET STCUNIT__TERM_COLOR_WHITE "Hello" STCUNIT__TERM_COLOR_RESET;
    TEST_ASSERT(stcunit__is_ansi_and_empty(ansi_only) == true, "should be ansi and empty");
    TEST_ASSERT(stcunit__is_ansi_and_empty(ansi_hello) == false, "should be ansi and not empty");
    TEST_RETURN
}

TEST_UNIT(strlen_sans_ansi_codes) {
    TEST_MARK("Will get length of string without standard ANSI escape sequences");
    const char *ansi_only = STCUNIT__TERM_COLOR_RESET STCUNIT__TERM_COLOR_WHITE "" STCUNIT__TERM_COLOR_RESET;
    const char *ansi_hello = STCUNIT__TERM_COLOR_RESET STCUNIT__TERM_COLOR_WHITE "Hello" STCUNIT__TERM_COLOR_RESET;
    TEST_ASSERT(stcunit__strlen_sans_ansi_codes(ansi_only) == 0, "should be zero");
    TEST_ASSERT(stcunit__strlen_sans_ansi_codes(ansi_hello) == 5, "should not be zero");

    TEST_MARK("Will get length of string without extended ANSI escape sequences");
    const char *ansi_extended = STCUNIT__TERM_COLOR_RESET "\x1b[38;5;230m" "A little yellow." STCUNIT__TERM_COLOR_RESET;
    TEST_ASSERT(stcunit__strlen_sans_ansi_codes(ansi_extended) == 16, "should not be zero");
    TEST_RETURN
}

TEST_UNIT(file_as_array) {
    TEST_MARK("Will read a file as an array of strings, and pass");
    const char *filename = "file_as_array.txt";
    char *words = strdup("The quick brown fox jumps over the lazy dog.");
    char *words_orig = words;
    if (!words) {
        TEST_THROW_ERROR("unable to allocate memory");
    }

    FILE *fp = fopen(filename, "w+");
    if (!fp) {
        TEST_THROW_ERROR("unable to open %s for writing", filename);
    }

    size_t dash_count = 0;
    const size_t step = 4;
    const char *token;
    for (size_t i = 0; (token = strsep(&words, " ")); i += step) {
        for (size_t n = 0; n < i; n++) {
            fputc('-', fp);
            dash_count++;
        }
        fprintf(fp, "%s\n", token);
    }
    free(words_orig);
    fclose(fp);

    size_t lines_count = 0;
    char **lines = stcunit__file_as_array(filename, &lines_count);
    if (!lines) {
        TEST_THROW_ERROR("unable to read back %s", filename);
    }
    for (size_t i = 0; i != lines_count; i++) {
        printf("line %zu: %s\n", i, lines[i]);
    }
    TEST_ASSERT(dash_count % step == 0, "number of dashes (%zu) not divisible by step (%zu)", dash_count, step);
    TEST_ASSERT(lines_count == 9, "panagram line count should be 9, got %zu", lines_count);
    TEST_ARRAY_FREE(lines, lines_count);
    remove(filename);
    TEST_RETURN
}

TEST_UNIT(file_contains) {
    TEST_MARK("Will examine the contents of a file, pass");
    const char *filename = "file_contains.txt";
    FILE *fp = fopen(filename, "w+");
    if (!fp) {
        TEST_THROW_ERROR("unable to open %s for writing", filename);
    }
    fprintf(fp, "0,1,2,3,4,5,6,7,8,9\n");
    fprintf(fp, "10,11,12,13,14,15,16,17,18,19\n");
    fprintf(fp, "20,21,22,23,24,25,26,27,28,29\n");
    fclose(fp);

    char *match = NULL;
    size_t match_lineno = 0;
    if (stcunit__file_contains(filename, "15", -1, -1, &match, &match_lineno) < 0) {
        free(match);
        TEST_THROW_ERROR("unable to read back %s", filename);
    }
    TEST_ASSERT(match != NULL, "match should not be NULL");
    TEST_ASSERT(match_lineno == 1, "expected line 1 but got %zu", match_lineno);
    free(match);
    match = NULL;

    if (stcunit__file_contains(filename, "25", 2, -1, &match, &match_lineno) < 0) {
        free(match);
        TEST_THROW_ERROR("unable to read back %s", filename);
    }
    TEST_ASSERT(match != NULL, "match should not be NULL");
    TEST_ASSERT(match_lineno == 2, "expected line 2 but got %zu", match_lineno);
    const char *value = strstr(match, "25");
    TEST_ASSERT(value != NULL, "value should not be NULL");
    TEST_ASSERT(strlen(value) >= 3, "value should be at least 3 characters");
    TEST_ASSERT(*(value + 2) == ',', "expected comma to follow value");
    free(match);
    match = NULL;


    TEST_RETURN
}

TEST_UNIT(get_format_length) {
    TEST_MARK("Will get the length of a %% format string.");
    const struct {
        const char *format_str;
        const char *expected_end;
        size_t expected_len;

    } testcase[] = {
        {.format_str = "this is not a formatted string", .expected_end = "this is not a formatted string", .expected_len = 0},
        {.format_str = "this is % corrected", .expected_end = " corrected", .expected_len = 1},
        {.format_str = "this is %lluok", .expected_end = "ok", .expected_len = 4},
        {.format_str = "this is %zuok", .expected_end = "ok", .expected_len = 3},
        {.format_str = "this is %sok", .expected_end = "ok", .expected_len = 2},
        {.format_str = "this is %100sok", .expected_end = "ok", .expected_len = 5},
        {.format_str = "this is %10.2dok", .expected_end = "ok", .expected_len = 6},
        {.format_str = "this is %#02xok", .expected_end = "ok", .expected_len = 5},
        {.format_str = "this is %-020iok", .expected_end = "ok", .expected_len = 6},
    };

    for (size_t i = 0; i < sizeof(testcase) / sizeof(testcase[0]); i++) {
        TEST_CHECKPOINT("CASE '%s'", testcase[i].format_str);
        const char *start = strpbrk(testcase[i].format_str, "%");
        if (!start) {
            start = testcase[i].format_str;
        }
        const size_t format_len = stcunit__get_format_length(start);
        printf("format_len = %zu\n", format_len);
        const char *format_end = start + format_len;
        printf("format_end = %s\n", format_end);

        TEST_ASSERT(format_len == testcase[i].expected_len, "expected %zu, but got %zu", testcase[i].expected_len, format_len);
        TEST_ASSERT(strcmp(format_end, testcase[i].expected_end) == 0, "expected '%s', but got '%s'", testcase[i].expected_end, format_end);
        const int problems = TEST_CHECKPOINT_FAILED();
        if (problems) {
            printf("CASE %zu failed with %d problem(s)\n", i, problems);
        }
    }
    TEST_RETURN
}

TEST_UNIT(hexdump) {
    TEST_MARK("Will produce a hexdump of a packed struct, examine the output, and pass");
    const struct __attribute__((packed)) Data {
        char c;
        const char c_note_padding[7];
        const char c_note[8];
        short sh;
        const char sh_note_padding[6];
        const char sh_note[8];
        int i;
        const char i_note_padding[4];
        const char i_note[8];
        long il;
        const char il_note[8];
        unsigned char uc;
        const char uc_note_padding[7];
        const char uc_note[8];
        unsigned short ush;
        const char ush_note_padding[6];
        const char ush_note[8];
        unsigned int ui;
        const char ui_note_padding[4];
        const char ui_note[8];
        unsigned long ul;
        const char ul_note[8];
        float f;
        const char f_note_padding[4];
        const char f_note[8];
        double d;
        const char d_note[8];
        const char s[8];
        const char s_note[8];
    } data = {
        .c = INT8_MAX,
        .c_note = "INT8",
        .sh = INT16_MAX,
        .sh_note = "INT16",
        .i = INT32_MAX,
        .i_note = "INT32",
        .il = INT64_MAX,
        .il_note = "INT64",
        .uc = UINT8_MAX,
        .uc_note = "UINT8",
        .ush = UINT16_MAX,
        .ush_note = "UINT16",
        .ui = UINT32_MAX,
        .ui_note = "UINT32",
        .ul = UINT64_MAX,
        .ul_note = "UINT64",
        .f = FLT_MAX,
        .f_note = "FLOAT",
        .d = DBL_MAX,
        .d_note = "DOUBLE",
        .s = "STCUNIT",
        .s_note = "STRING",
    };

    const char *filename = "dump.txt";

    // Save a copy of the hexdump output to parse
    TEST_CAPTURE_OUTPUT_START(filename);
    stcunit__hexdump(stdout, &data, sizeof(data));
    TEST_CAPTURE_OUTPUT_STOP();

    // Verify data in the struct at a known offset
    const unsigned char *s_off = (unsigned char *) &data + offsetof(struct Data, s);
    TEST_ASSERT(strncmp((char *) s_off, "STCUNIT", 8) == 0, "unexpected value at offset");

    // The data should be represented 1:1 in the hexdump output. Verify the offset.
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        TEST_THROW_ERROR("unable to open file: %s (%s)", filename, strerror(errno));
    }

    char line[80] = {0};
    // Dump the contents
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }
    rewind(fp);

    // Find the line describing s_off
    while (fgets(line, sizeof(line), fp) != NULL) {
        const size_t len = strlen(line);
        if (!len) {
            continue;
        }
        // The first 8 characters are the base-16 offset
        line[8] = '\0';
        const ptrdiff_t hexdump_offset = strtol(line, NULL, 16);
        if (hexdump_offset == s_off - (unsigned char *) &data) {
            TEST_ASSERT(strlen(line) == 8, "expected 8, got %zu", strlen(line));
            const char *line_remaining = &line[10];
            const char *hexdump_ascii = &line_remaining[strlen(line_remaining)] - 17; // 16 CHAR + 1 LF
            TEST_ASSERT(strncmp(hexdump_ascii, "STCUNIT", 7) == 0, "expected STCUNIT at ASCII dump offset, got '%s'", hexdump_ascii);
        }
    }
    fclose(fp);
    TEST_RETURN
}

static void short_delay(void) {
    const struct timespec delay = {.tv_sec = 0, .tv_nsec = random() % 1000000000L / 10L};
    printf("Sleeping for %0.2fms\n", (double) (delay.tv_sec + delay.tv_nsec) / 1e6);
    nanosleep(&delay, NULL);
}

static int setup(void) {
    puts("Inside setup");
    short_delay();
    return 0;
}

static int teardown(void) {
    puts("Inside teardown");
    short_delay();
    return 0;
}

TEST_SUITE("Showcase") {
    TEST_SUITE_SET_FIXTURE_SETUP(setup);
    TEST_SUITE_SET_FIXTURE_TEARDOWN(teardown);

    const TEST_UNIT_FN tests[] = {
        // Result management
        TEST_UNIT_REPR(pass),
        TEST_UNIT_REPR(fail),
        TEST_UNIT_REPR(error),
        TEST_UNIT_REPR(skip),
        // State management
        TEST_UNIT_REPR(checkpoint),
        // Assertions
        TEST_UNIT_REPR(assert),
        TEST_UNIT_REPR(assert_with_formatting),
        // Output redirection
        TEST_UNIT_REPR(redirect_capture_output_start_stop),
        // File management
        TEST_UNIT_REPR(file_contains),
        TEST_UNIT_REPR(file_as_array),
        // Helpers
        TEST_UNIT_REPR(is_ansi_and_empty),
        TEST_UNIT_REPR(strlen_sans_ansi_codes),
        TEST_UNIT_REPR(get_format_length),
        TEST_UNIT_REPR(hexdump),
    };
    TEST_SUITE_RUN(tests)
    TEST_SUITE_RETURN
}
