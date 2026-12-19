/*
 * Copyright (C) 2026 Association of Universities for Research in Astronomy (AURA)
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef STCUNIT_H
#define STCUNIT_H

#define STCUNIT__USE_BT 0
#if defined(STCUNIT__USE_BT_EXECINFO)
#undef STCUNIT__USE_BT
#define STCUNIT__USE_BT 1
#include <execinfo.h>
#endif
#if defined(STCUNIT__USE_BT_LIBBACKTRACE)
#undef STCUNIT__USE_BT
#define STCUNIT__USE_BT 1
#include <backtrace.h>
#endif
#include <math.h>
#include <time.h>
#include <fcntl.h>
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>

/**
 * Defines
 */
#define STCUNIT__INTERNAL_VERSION_MAJOR "2"
#define STCUNIT__INTERNAL_VERSION_MINOR "0"
#define STCUNIT__INTERNAL_VERSION_PATCH "2"
#define STCUNIT__INTERNAL_VERSION \
    STCUNIT__INTERNAL_VERSION_MAJOR "." \
    STCUNIT__INTERNAL_VERSION_MINOR "." \
    STCUNIT__INTERNAL_VERSION_PATCH
#define STCUNIT__INTERNAL_PATH_MAX 4096
#define STCUNIT__INTERNAL_SYMBOL_PREFIX "stcunit__"
#define STCUNIT__INTERNAL_SYMBOL_TEST_PREFIX "test__"
#define STCUNIT__TEST_SUITE_NAME_MAX 255
#define STCUNIT__TEST_FILE_ARRAY_CHUNK 1024

// Terminal colors
#define STCUNIT__TERM_COLOR_RESET "\033[0m"
#define STCUNIT__TERM_COLOR_BLACK "\033[30m"
#define STCUNIT__TERM_COLOR_RED "\033[31m"
#define STCUNIT__TERM_COLOR_GREEN "\033[32m"
#define STCUNIT__TERM_COLOR_YELLOW "\033[33m"
#define STCUNIT__TERM_COLOR_BLUE "\033[34m"
#define STCUNIT__TERM_COLOR_MAGENTA "\033[35m"
#define STCUNIT__TERM_COLOR_CYAN "\033[36m"
#define STCUNIT__TERM_COLOR_WHITE "\033[37m"
#define STCUNIT__TERM_COLOR_BOLD "\033[1m"
#define STCUNIT__TERM_COLOR_BRIGHT_BLACK "\033[90m"
#define STCUNIT__TERM_COLOR_BRIGHT_RED "\033[91m"
#define STCUNIT__TERM_COLOR_BRIGHT_GREEN "\033[92m"
#define STCUNIT__TERM_COLOR_BRIGHT_YELLOW "\033[93m"
#define STCUNIT__TERM_COLOR_BRIGHT_BLUE "\033[94m"
#define STCUNIT__TERM_COLOR_BRIGHT_MAGENTA "\033[95m"
#define STCUNIT__TERM_COLOR_BRIGHT_CYAN "\033[96m"
#define STCUNIT__TERM_COLOR_BRIGHT_WHITE "\033[97m"
#define STCUNIT__TERM_COLOR_BG_BLACK "\033[40m"
#define STCUNIT__TERM_COLOR_BG_RED "\033[41m"
#define STCUNIT__TERM_COLOR_BG_GREEN "\033[42m"
#define STCUNIT__TERM_COLOR_BG_YELLOW "\033[43m"
#define STCUNIT__TERM_COLOR_BG_BLUE "\033[44m"
#define STCUNIT__TERM_COLOR_BG_MAGENTA "\033[45m"
#define STCUNIT__TERM_COLOR_BG_CYAN "\033[46m"
#define STCUNIT__TERM_COLOR_BG_WHITE "\033[47m"

// ANSI Control Sequence Introducer (CSI)
#define STCUNIT__ANSI_CSI_ESC_1 0x1b // ESC
#define STCUNIT__ANSI_CSI_ESC_2 0x5b // '['

#define STCUNIT__ANSI_CSI_PARAM_LOW 0x30 // '0'
#define STCUNIT__ANSI_CSI_PARAM_HIGH 0x3f // '?'

#define STCUNIT__ANSI_CSI_INTR_LOW 0x20 // ' '
#define STCUNIT__ANSI_CSI_INTR_HIGH 0x2F // '/'

#define STCUNIT__ANSI_CSI_FINAL_LOW 0x40 // '@'
#define STCUNIT__ANSI_CSI_FINAL_HIGH 0x7e // '~'

/**
 * Globals
 */
static const char *TEST_SUITE_NAME;
static char TEST_SUITE_WORKSPACE_DIR[STCUNIT__INTERNAL_PATH_MAX];
static char TEST_SUITE_LOG_DIR[STCUNIT__INTERNAL_PATH_MAX];
static char TEST_SUITE_SKIP_EXIT_CODE = 0;

// Valid unit_test_fixture array indicies
enum {
    STCUNIT__FIXTURE_FUNC_SETUP = 0,
    STCUNIT__FIXTURE_FUNC_TEARDOWN,
    STCUNIT__FIXTURE_FUNC_ARRAY_MAX,
};

//Valid unit_test return codes
enum {
    STCUNIT__TEST_PASS = 0,
    STCUNIT__TEST_FAIL,
    STCUNIT__TEST_ERROR,
    STCUNIT__TEST_SKIP,
    STCUNIT__TEST_STATS_ARRAY_MAX,
};

// Function pointers
typedef int (*stcunit__test_fn)(void);
typedef int (*stcunit__test_fixture_fn)(void);

// Fixtures
stcunit__test_fixture_fn STCUNIT__TEST_SUITE_FIXTURES[STCUNIT__FIXTURE_FUNC_ARRAY_MAX] = {NULL, NULL};

// Compile-time info
struct {
    int fortifiy_source; // -D_FORTIFY_SOURCE=n
    int stack_protector; // -fstack-protector{-all,-strong}
    int asan;            // -fsanitize=asan
    int coverage;        // --coverage
} stcunit__features;

// Environment options
struct {
    // Increased output verbosity
    int verbose;
    // Do not delete the output log for each unit test
    int keep_logs;
    // Print a backtrace on failures, errors, and skipped tests
    int backtrace;
    // The workspace directory to use other than the default path
    char workspace_dir[STCUNIT__INTERNAL_PATH_MAX];
} stcunit__options;

// IO redirection descriptor
struct stcunit__io_redirect {
    int fd_stdout;
    int fd_stderr;
    char filename[STCUNIT__INTERNAL_PATH_MAX];
    char unit_name[255];
    char unit_suite[255];
};

struct stcunit_stopwatch {
    struct timespec start;
    struct timespec end;
} STCUNIT__SUITE_SW,
    STCUNIT__FIXTURE_SETUP_SW,
    STCUNIT__FIXTURE_TEARDOWN_SW,
    STCUNIT__UNIT_SW;

/**
 * Public API
 */
#define TEST_UNIT_FN stcunit__test_fn
#define TEST_ARRAY_FREE(PTR, COUNT) \
    do { \
        for (size_t LOCAL_I = 0; LOCAL_I < (COUNT); LOCAL_I++) { \
            free((PTR)[LOCAL_I]); \
            (PTR)[LOCAL_I] = NULL; \
        } \
        free((PTR)); \
        (PTR) = NULL; \
    } while (0)

#define TEST_THROW(ACTION) stcunit__test_throw(ACTION, &TEST_LOCAL_REDIRECT);

#define TEST_THROW_ERROR(MESSAGE, ...) \
    do { \
        if (MESSAGE && strlen(MESSAGE)) { \
            stcunit__msg(stderr, STCUNIT__TERM_COLOR_RED "EXCEPTION: " STCUNIT__TERM_COLOR_RESET, \
                "", STCUNIT__TERM_COLOR_RESET MESSAGE, ##__VA_ARGS__); \
            stcunit__msg(stderr, STCUNIT__TERM_COLOR_RED "LOCATION: ", "", STCUNIT__TERM_COLOR_RESET "%s:%d", __FILE__, __LINE__); \
            fprintf(stderr, "\n"); \
        } \
        return TEST_THROW(STCUNIT__TEST_ERROR); \
    } while (0)

#define TEST_THROW_FAIL(MESSAGE, ...) \
    do { \
        if (MESSAGE && strlen(MESSAGE)) { \
            stcunit__msg(stderr, STCUNIT__TERM_COLOR_RED "EXCEPTION: " STCUNIT__TERM_COLOR_RESET, "", MESSAGE, \
                ##__VA_ARGS__); \
            stcunit__msg(stderr, STCUNIT__TERM_COLOR_RED "LOCATION: ", "", STCUNIT__TERM_COLOR_RESET "%s:%d", __FILE__, __LINE__); \
            fprintf(stderr, "\n"); \
        } \
        return TEST_THROW(STCUNIT__TEST_FAIL); \
    } while (0)

#define TEST_THROW_SKIP(MESSAGE, ...) \
    do { \
        if (MESSAGE && strlen(MESSAGE)) { \
            stcunit__msg(stderr, STCUNIT__TERM_COLOR_BRIGHT_CYAN "REASON: " STCUNIT__TERM_COLOR_YELLOW, "", MESSAGE, \
                ##__VA_ARGS__); \
            stcunit__msg(stderr, STCUNIT__TERM_COLOR_BRIGHT_CYAN "LOCATION: ", "", STCUNIT__TERM_COLOR_RESET "%s:%d", __FILE__, __LINE__); \
            fprintf(stderr, "\n"); \
        } \
        return TEST_THROW(STCUNIT__TEST_SKIP); \
    } while (0)

#define TEST_STATS_UPDATE(RES) \
    do { \
        stcunit__stats_update(TEST_LOCAL_STATS, (RES)); \
    } while (0);


// Disable line buffering (useful for CI)
#define TEST_DISABLE_BUFFERING() \
    do { \
        setvbuf(stdout, NULL, _IONBF, 0); \
        setvbuf(stderr, NULL, _IONBF, 0); \
    } while (0)

// Set checkpoint
#define TEST_CHECKPOINT(MSG, ...) \
    do { \
        stcunit__msg(stdout, STCUNIT__TERM_COLOR_BRIGHT_CYAN "CHECKPOINT" STCUNIT__TERM_COLOR_RESET, "", \
            " #%d: " MSG STCUNIT__TERM_COLOR_RESET, TEST_LOCAL_CHECKPOINT_CALL_COUNT, ##__VA_ARGS__); \
        TEST_LOCAL_CHECKPOINT = TEST_LOCAL_ERROR_COUNT; \
        TEST_LOCAL_CHECKPOINT_CALL_COUNT++; \
    } while (0)

// Get checkpoint state
#define TEST_CHECKPOINT_FAILED() (TEST_LOCAL_ERROR_COUNT - TEST_LOCAL_CHECKPOINT) != 0

#define TEST_SUITE(NAME) \
    int main(int argc, char *argv[]) { \
        (void) argc; \
        (void) argv; \
        (void) TEST_SUITE_SKIP_EXIT_CODE; \
        stcunit__configure_globals(); \
        if (TEST_VERBOSE()) { \
            puts(""); \
            stcunit__show_lib_info(); \
            puts(""); \
        } \
        TEST_SUITE_NAME = stcunit__get_safe_name(NAME); \
        stcunit__test_suite_enter_workspace_dir(TEST_SUITE_NAME); \
        stcunit__make_log_dir(); \
        int TEST_LOCAL_STATS[STCUNIT__TEST_STATS_ARRAY_MAX] = {0}; \
        stcunit__msg(stdout, NULL, STCUNIT__TERM_COLOR_BRIGHT_BLUE "SUITE", "%s%s...%s", \
            STCUNIT__TERM_COLOR_BRIGHT_WHITE, TEST_SUITE_NAME, STCUNIT__TERM_COLOR_RESET); \
        if (TEST_VERBOSE()) { \
            stcunit__show_exe_info(); \
        } \
        // No closing brace. Body of the main function starts here.

#define TEST_SUITE_RETURN \
    stcunit__stats_show(TEST_LOCAL_STATS, TEST_SUITE_NAME); \
    if (TEST_LOCAL_STATS[STCUNIT__TEST_FAIL] || TEST_LOCAL_STATS[STCUNIT__TEST_ERROR]) { \
        return 1; \
    } \
    return 0; \
    } // DO NOT REMOVE THIS BRACE

#define TEST_SUITE_RUN(TESTFUNC_ARRAY) \
    TEST_DISABLE_BUFFERING(); \
    const size_t TEST_LOCAL_TESTFUNC_COUNT = sizeof((TESTFUNC_ARRAY)) / sizeof((TESTFUNC_ARRAY)[0]); \
    stcunit__stopwatch_start(&STCUNIT__SUITE_SW); \
    for (size_t i = 0; i < TEST_LOCAL_TESTFUNC_COUNT; i++) { \
        char *cwd = getcwd(NULL, 0); \
        const stcunit__test_fn TEST_LOCAL_TESTFUNC = (TESTFUNC_ARRAY)[i]; \
        const int TEST_LOCAL_RESULT = TEST_LOCAL_TESTFUNC(); \
        if (chdir(cwd) < 0) { \
            fprintf(stderr, "%s: unable to return from workspace directory (%s)\n", cwd ? cwd : "INVALID", strerror(errno)); \
            exit(EXIT_FAILURE); \
        } \
        free(cwd); \
        TEST_STATS_UPDATE(TEST_LOCAL_RESULT); \
    } \
    stcunit__stopwatch_end(&STCUNIT__SUITE_SW);

#define TEST_SUITE_SET_FIXTURE_SETUP(func) \
    do { \
        STCUNIT__TEST_SUITE_FIXTURES[STCUNIT__FIXTURE_FUNC_SETUP] = (func); \
    } while (0)

#define TEST_SUITE_SET_FIXTURE_TEARDOWN(func) \
    do { \
        STCUNIT__TEST_SUITE_FIXTURES[STCUNIT__FIXTURE_FUNC_TEARDOWN] = (func); \
    } while (0)

#define TEST_SUITE_FIXTURE_RUN(FIXTURE, REDIRECT) \
    do { \
        if (STCUNIT__TEST_SUITE_FIXTURES[FIXTURE]) { \
            if (STCUNIT__TEST_SUITE_FIXTURES[FIXTURE]()) { \
                fprintf(stderr, STCUNIT__TERM_COLOR_RED "FIXTURE EXCEPTION: " STCUNIT__TERM_COLOR_RESET \
                    "fixture[%d] returned non-zero\n", (FIXTURE)); \
                fprintf(stderr, STCUNIT__TERM_COLOR_RED "LOCATION: %s:%d\n\n", __FILE__, __LINE__ ); \
                stcunit__backtrace_show("TEST DEFINITION"); \
                stcunit__io_redirect_output_restore((REDIRECT)); \
                stcunit__io_redirect_output_dump((REDIRECT)); \
                exit(EXIT_FAILURE); \
            } \
        } \
    } while (0)

/* Generate a function signature suffixed with FUNC_NAME and configure local variables
 * required by other unit test functions
 *
 * TEST_RETURN must be called to properly close the signature
 *
 * // Basic test definition
 * TEST_UNIT(mytest) {
 *     // To skip a test that is broken or not implemented
 *     // TEST_THROW_SKIP("Reason here")
 *
 *     // To fail a test with an error (i.e. can't continue)
 *     //if (condition) {
 *     //    TEST_THROW_ERROR("Because condition");
 *     //}
 *
 *     // Asserts
 *     TEST_ASSERT(value == 1234, "expected %d, got %d", value);
 *     TEST_ASSERT(stuff == 4321, "%s", "nothing to format here");
 *
 *     // Clean up
 *     TEST_RETURN
 * }
 *
 *
 * TEST_SUITE() {
 *     TEST_UNIT_FN tests[] = {
 *         TEST_UNIT_REPR(mytest),
 *     };
 *     TEST_SUITE_RUN(tests)
 *     TEST_SUITE_RETURN
 * }
 *
 * @param FUNC_NAME function name
 */
#define TEST_UNIT(FUNC_NAME) \
    static inline int test__##FUNC_NAME(void) { \
        struct stcunit__io_redirect TEST_LOCAL_REDIRECT = {0}; \
        struct stcunit__io_redirect TEST_USER_REDIRECT = {0}; \
        char TEST_LOCAL_UNIT_NAME_REPR[sizeof(TEST_LOCAL_REDIRECT.unit_name)] = {0}; \
        snprintf(TEST_LOCAL_UNIT_NAME_REPR, sizeof(TEST_LOCAL_UNIT_NAME_REPR), "%s", \
            strstr(__func__, STCUNIT__INTERNAL_SYMBOL_TEST_PREFIX) + strlen(STCUNIT__INTERNAL_SYMBOL_TEST_PREFIX)); \
        if (!strlen(TEST_LOCAL_UNIT_NAME_REPR)) { \
            fprintf(stderr, "\nERROR: TEST_UNIT([name]) cannot be empty\n"); \
            exit(EXIT_FAILURE); \
        } \
        (void) TEST_USER_REDIRECT; \
        int TEST_LOCAL_ERROR_COUNT = 0; \
        int TEST_LOCAL_CHECKPOINT = 0; \
        (void) TEST_LOCAL_CHECKPOINT; \
        int TEST_LOCAL_CHECKPOINT_CALL_COUNT = 0; \
        (void) TEST_LOCAL_CHECKPOINT_CALL_COUNT; \
        char TEST_LOCAL_WORKSPACE_DIR[STCUNIT__INTERNAL_PATH_MAX] = {0}; \
        stcunit__test_suite_enter_local_workspace_dir(TEST_LOCAL_WORKSPACE_DIR, sizeof(TEST_LOCAL_WORKSPACE_DIR), TEST_LOCAL_UNIT_NAME_REPR); \
        printf(STCUNIT__TERM_COLOR_BRIGHT_BLUE "  UNIT" STCUNIT__TERM_COLOR_RESET STCUNIT__TERM_COLOR_BRIGHT_WHITE \
            " %s... " STCUNIT__TERM_COLOR_RESET, TEST_LOCAL_UNIT_NAME_REPR); \
        stcunit__io_redirect_init(&TEST_LOCAL_REDIRECT, TEST_LOCAL_UNIT_NAME_REPR, TEST_LOCAL_WORKSPACE_DIR, "_capture.log"); \
        stcunit__io_redirect_output(&TEST_LOCAL_REDIRECT); \
        stcunit__stopwatch_start(&STCUNIT__FIXTURE_SETUP_SW); \
        TEST_SUITE_FIXTURE_RUN(STCUNIT__FIXTURE_FUNC_SETUP, &TEST_LOCAL_REDIRECT); \
        stcunit__stopwatch_end(&STCUNIT__FIXTURE_SETUP_SW); \
        stcunit__stopwatch_start(&STCUNIT__UNIT_SW);

#define TEST_UNIT_REPR(FUNC_NAME) test__##FUNC_NAME

#define TEST_RETURN \
    do { \
        if (TEST_LOCAL_ERROR_COUNT) { \
            return TEST_THROW(STCUNIT__TEST_FAIL); \
        } \
        return TEST_THROW(STCUNIT__TEST_PASS); \
    } while (0); \
    } // DO NOT REMOVE THIS BRACE

#define TEST_MARK(DESC, ...) \
    do { \
        printf(STCUNIT__TERM_COLOR_BRIGHT_CYAN "MARK: " STCUNIT__TERM_COLOR_RESET); \
        printf((DESC), ##__VA_ARGS__); \
        printf("%s\n", STCUNIT__TERM_COLOR_RESET); \
    } while (0)

#define TEST_ASSERT(COND, REASON, ...) \
    do { \
        if (TEST_VERBOSE()) { \
            stcunit__msg(stdout, STCUNIT__TERM_COLOR_BRIGHT_CYAN "ASSERT: " STCUNIT__TERM_COLOR_RESET, "", \
                STCUNIT__TERM_COLOR_MAGENTA #COND STCUNIT__TERM_COLOR_RESET, ##__VA_ARGS__); \
        } \
        if (!(COND)) { \
            stcunit__msg(stderr, STCUNIT__TERM_COLOR_RED "ASSERT FAILED: ", "", STCUNIT__TERM_COLOR_RESET #COND STCUNIT__TERM_COLOR_RESET, ##__VA_ARGS__); \
            stcunit__msg(stderr, STCUNIT__TERM_COLOR_RED "REASON: ", "", STCUNIT__TERM_COLOR_RESET REASON STCUNIT__TERM_COLOR_RESET, ##__VA_ARGS__); \
            stcunit__msg(stderr, STCUNIT__TERM_COLOR_RED "LOCATION: ", "", STCUNIT__TERM_COLOR_RESET "%s:%d", __FILE__, __LINE__); \
            fprintf(stderr, "\n"); \
            TEST_LOCAL_ERROR_COUNT++; \
            stcunit__backtrace_show("ASSERTION"); \
        } \
    } while (0)

#define TEST_CAPTURE_OUTPUT_START(LOGNAME) \
    do { \
        TEST_USER_REDIRECT = stcunit__io_redirect_capture_start(TEST_LOCAL_UNIT_NAME_REPR, ".", (LOGNAME)); \
    } while (0)

#define TEST_CAPTURE_OUTPUT_STOP() \
    do { \
        stcunit__io_redirect_capture_stop(&TEST_USER_REDIRECT); \
        memset(&TEST_USER_REDIRECT, 0, sizeof(TEST_USER_REDIRECT)); \
    } while (0)

#define TEST_HEXDUMP(STREAM, DATA, SIZE) stcunit__hexdump((STREAM), (DATA), (SIZE))
#define TEST_VERBOSE() stcunit__is_verbose()
#define TEST_FILE_AS_ARRAY(FILENAME, LINES_COUNT) stcunit__file_as_array((FILENAME), (LINES_COUNT))
#define TEST_FILE_CONTAINS(FILENAME, PATTERN, RANGE_START, RANGE_END, RESULT, RESULT_LINENO) \
    stcunit__file_contains((FILENAME), (PATTERN), (RANGE_START), (RANGE_END), (RESULT), (RESULT_LINENO))

/**
 * Internal API
 */

static inline void stcunit__show_lib_info(void) {
    printf("STCUNIT v%s\n", STCUNIT__INTERNAL_VERSION);
    printf("Copyright (C) 2026 Association of Universities for Research in Astronomy (AURA)\n");
}

static inline int stcunit__is_verbose(void) {
#ifdef STCUNIT__DEBUG
    // Always enable verbose output during development
    return 1;
#else
    if (stcunit__options.verbose) {
        return 1;
    }
#endif
    return 0;
}

static inline void stcunit__stopwatch_reset(struct stcunit_stopwatch *sw) {
    memset(&sw->end, 0, sizeof(sw->end));
    memset(&sw->start, 0, sizeof(sw->start));
}

static inline void stcunit__stopwatch_start(struct stcunit_stopwatch *sw) {
    if (clock_gettime(CLOCK_MONOTONIC, &sw->start)) {
        fprintf(stderr, "error: unable to read hardware clock: %s", strerror(errno));
        exit(EXIT_FAILURE);
    }
}

static inline void stcunit__stopwatch_end(struct stcunit_stopwatch *sw) {
    if (clock_gettime(CLOCK_MONOTONIC, &sw->end)) {
        fprintf(stderr, "error: unable to read hardware clock: %s", strerror(errno));
        exit(EXIT_FAILURE);
    }
}

static inline double stcunit__stopwatch_elapsed(const struct stcunit_stopwatch *sw) {
    const double result = (double)(sw->end.tv_sec - sw->start.tv_sec) + (double)(sw->end.tv_nsec - sw->start.tv_nsec) / 1e9;
    return result;
}

#if defined(STCUNIT__USE_BT_EXECINFO)
static inline void stcunit__backtrace_show(const char *what) {
    if (!stcunit__options.backtrace) {
        return;
    }
    void *frames[64];
    const int count = backtrace(frames, sizeof(frames) / sizeof(frames[0]));
    fprintf(stdout, STCUNIT__TERM_COLOR_RED "BACKTRACE: %s\n" STCUNIT__TERM_COLOR_RESET, what);

    char **symbols = backtrace_symbols(frames, count);
    if (!symbols) {
        return;
    }

    FILE *stream = stderr;
    for (int i = 0; i < count; i++) {
        if (strstr(symbols[i], "libc") ||
            strstr(symbols[i], "libsystem") ||
            strstr(symbols[i], "libSystem")) {
            continue;
        }
        fprintf(stream, "  %s\n", symbols[i]);
    }
    fprintf(stream, "\n");
    free(symbols);
}
#elif defined(STCUNIT__USE_BT_LIBBACKTRACE)
static inline void stcunit__backtrace_error(void *data, const char *message, int errnum) {
    FILE *stream = data;
    fprintf(stream, "libbacktrace: %s (error %d)\n", message, errnum);
}

static inline int stcunit__backtrace_frame(void *data, uintptr_t pc, const char *filename, int line, const char *function) {
    if (!stcunit__is_verbose() && function) {
        if (strncmp(function, STCUNIT__INTERNAL_SYMBOL_PREFIX, strlen(STCUNIT__INTERNAL_SYMBOL_PREFIX)) == 0) {
            return 0;
        }
    }
    FILE *stream = data;
    char lineno[100] = {0};
    char pcs[100] = {0};
    snprintf(lineno, sizeof(lineno), "%d", line);
    snprintf(pcs, sizeof(pcs), "%#lx", pc);
    fprintf(stream, "%s%s%s%s%s%s%s",
        function ? "  ": "",
        function ? function : "",
        function ? " at " : "",
        filename ? filename : "",
        function ? ":" : "",
        function ? lineno : "",
        function ? "\n" : ""
    );

    return 0;
}

static inline void stcunit__backtrace_show(const char *what) {
    if (!stcunit__options.backtrace) {
        return;
    }

    FILE *stream = stderr;
    static struct backtrace_state *state;
    if (state == NULL) {
        state = backtrace_create_state(NULL, 0, stcunit__backtrace_error, stream);
    }
    if (state != NULL) {
        fprintf(stream, STCUNIT__TERM_COLOR_RED "BACKTRACE: %s\n" STCUNIT__TERM_COLOR_RESET, what);
        backtrace_full(state, 1, stcunit__backtrace_frame, stcunit__backtrace_error, stream);
        fprintf(stream, "\n");
    }
}
#else
static inline void stcunit__backtrace_show(const char *what) {
    (void) what;
    FILE *stream = stderr;
    fprintf(stream, "\n");
}
#endif

static inline void stcunit__mkdirs(const char *path, const mode_t mode) {
    const size_t len = strlen(path);
    if (!len) {
        fprintf(stdout, "refusing to create an empty directory\n");
        exit(EXIT_FAILURE);
    }
    char *d = strdup(path);
    if (!d) {
        fprintf(stdout, "unable to duplicate directory path\n");
        exit(EXIT_FAILURE);
    }

    for (size_t i = 0; i < len; i++) {
        char *p = &d[i];
        if (*p != '/') {
            continue;
        }
        *p = '\0';
        if (!strlen(d)) {
            *p = '/';
            continue;
        }
        if (mkdir(d, mode) < 0 && errno != EEXIST) {
            fprintf(stdout, "unable to create directory: %s\n", d);
            free(d);
            exit(EXIT_FAILURE);
        }
        *p = '/';
    }
    if (mkdir(d, mode) < 0 && errno != EEXIST) {
        fprintf(stdout, "unable to create directory: %s\n", d);
        free(d);
        exit(EXIT_FAILURE);
    }
    free(d);
}

/**
 * Sanitize a test suite name so it can be used as a directory name on the filesystem
 * @param s name of the test suite
 * @return safe name
 */
static inline const char *stcunit__get_safe_name(const char *s) {
    static char name[STCUNIT__TEST_SUITE_NAME_MAX] = {0};
    const char *a_path = strrchr(s, '/');
    if (a_path && strlen(a_path)) {
        s = a_path + 1;
    }

    const int len = snprintf(name, sizeof(name), "%s", s);
    if (len >= (int) sizeof(name)) {
        fprintf(stderr, "Test suite name is too long (>%zu characters)! String truncated!\n", sizeof(name) - 1);
    }
    for (size_t i = 0; i < strlen(s); i++) {
        if (iscntrl(name[i]) || isblank(name[i]) || isspace(name[i])) {
            name[i] = '_';
        }
    }
    return name;
}

static inline void stcunit__show_exe_info(void) {
    const char *ssp_type;
    switch (stcunit__features.stack_protector) {
        case 1:
            ssp_type = "Yes (all)";
            break;
        case 2:
            ssp_type = "Yes (strong)";
            break;
        case 3:
            ssp_type = "Yes";
            break;
        default:
            ssp_type = "";
    }
    fprintf(stdout, STCUNIT__TERM_COLOR_BRIGHT_BLUE "   EXE"
        " %sCompiled with _FORTIFY_SOURCE...%s %s (level %d)%s\n", STCUNIT__TERM_COLOR_BRIGHT_WHITE,
        STCUNIT__TERM_COLOR_RESET, stcunit__features.fortifiy_source ? "Yes" : "No", stcunit__features.fortifiy_source,
        STCUNIT__TERM_COLOR_RESET);
    fprintf(stdout, STCUNIT__TERM_COLOR_BRIGHT_BLUE "   EXE"
        " %sCompiled with stack protector...%s %s%s\n",
        STCUNIT__TERM_COLOR_BRIGHT_WHITE, STCUNIT__TERM_COLOR_RESET, ssp_type, STCUNIT__TERM_COLOR_RESET);
    fprintf(stdout, STCUNIT__TERM_COLOR_BRIGHT_BLUE "   EXE"
        " %sCompiled with AddressSanitizer...%s %s%s\n",
        STCUNIT__TERM_COLOR_BRIGHT_WHITE, STCUNIT__TERM_COLOR_RESET, stcunit__features.asan ? "Yes" : "No",
        STCUNIT__TERM_COLOR_RESET);
    fprintf(stdout, STCUNIT__TERM_COLOR_BRIGHT_BLUE "   EXE"
        " %sCompiled with coverage...%s %s%s\n",
        STCUNIT__TERM_COLOR_BRIGHT_WHITE, STCUNIT__TERM_COLOR_RESET, stcunit__features.coverage ? "Yes" : "No",
        STCUNIT__TERM_COLOR_RESET);
    fprintf(stdout, STCUNIT__TERM_COLOR_BRIGHT_BLUE "   EXE"
        " %sCompiled with backtrace support...%s %s%s\n",
        STCUNIT__TERM_COLOR_BRIGHT_WHITE, STCUNIT__TERM_COLOR_RESET, STCUNIT__USE_BT ? "Yes" : "No",
        STCUNIT__TERM_COLOR_RESET);
}

static inline void stcunit__test_suite_enter_workspace_dir(const char *suite_name) {
    const char *user_workspace_dir = stcunit__options.workspace_dir;
    if (strlen(user_workspace_dir)) {
        snprintf(TEST_SUITE_WORKSPACE_DIR, sizeof(TEST_SUITE_WORKSPACE_DIR), "%s", user_workspace_dir);
    } else {
        char *rp = realpath(".", NULL);
        snprintf(TEST_SUITE_WORKSPACE_DIR, sizeof(TEST_SUITE_WORKSPACE_DIR), "%s/stcunit_workspace", rp ? rp : ".");
        free(rp);
    }
    snprintf(TEST_SUITE_WORKSPACE_DIR + strlen(TEST_SUITE_WORKSPACE_DIR), sizeof(TEST_SUITE_WORKSPACE_DIR) - strlen(TEST_SUITE_WORKSPACE_DIR), "/%s", suite_name);

    stcunit__mkdirs(TEST_SUITE_WORKSPACE_DIR, 0700);
    if (chdir(TEST_SUITE_WORKSPACE_DIR) < 0 && errno != EEXIST) {
        fprintf(stderr, "unable to enter workspace directory: %s (%s)\n", TEST_SUITE_WORKSPACE_DIR, strerror(errno));
        exit(EXIT_FAILURE);
    }
}

static inline void stcunit__test_suite_enter_local_workspace_dir(char *local_workspace_dir, const size_t maxlen, const char *local_name) {
    const int len = snprintf(local_workspace_dir, maxlen, "%s/%s", TEST_SUITE_WORKSPACE_DIR, local_name);
    if (len >= (int) maxlen) {
        fprintf(stderr, "%s: local workspace exceeds maximum path length (%zu)\n", local_workspace_dir, maxlen);
        exit(EXIT_FAILURE);
    }

    stcunit__mkdirs(local_workspace_dir, 0700);
    if (chdir(local_workspace_dir) < 0) {
        fprintf(stderr, "%s: unable to enter local unit test workspace directory (%s)\n", local_workspace_dir, strerror(errno));
        exit(EXIT_FAILURE);
    }
}

static inline void stcunit__make_log_dir(void) {
    snprintf(TEST_SUITE_LOG_DIR, sizeof(TEST_SUITE_LOG_DIR), "%s", TEST_SUITE_WORKSPACE_DIR);
    const size_t len = strlen(TEST_SUITE_LOG_DIR);
    if (!len) {
        fprintf(stdout, "TEST_SUITE_LOG_DIR is empty\n");
        exit(EXIT_FAILURE);
    }
    stcunit__mkdirs(TEST_SUITE_LOG_DIR, 0700);
}

static inline bool stcunit__getenv_boolean(const char *key) {
    const char *raw = getenv(key);
    if (!raw) {
        return false;
    }
    char *value = strdup(raw);
    if (!value) {
        fprintf(stderr, "unable to duplicate environment variable %s", key);
        exit(EXIT_FAILURE);
    }
    char *value_orig = value;

    // Strip leading whitespace
    while (isspace(*value)) {
        value++;
    }
    // Strip trailing whitespace
    for (size_t i = strlen(value) ? strlen(value) - 1 : 0; isspace(value[i]); --i) {
        value[i] = '\0';
    }

    // Check truth
    bool final = false;
    if (strcasecmp(value, "true") == 0 ||
        strcasecmp(value, "yes") == 0 ||
        strcasecmp(value, "y") == 0 ||
        // negative integer values are false
        strtoll(value, NULL, 10) > 0) {
        final = true;
    }
    free(value_orig);
    return final;
}

static inline void stcunit__configure_globals(void) {
    /**
     * Diagnostic compile-time information
     */
    stcunit__features.fortifiy_source =
#ifdef __USE_FORTIFY_LEVEL
        __USE_FORTIFY_LEVEL;
#else
            0;
#endif

    stcunit__features.asan =
    #ifdef __SANITIZE_ADDRESS__
        1;
#else
            0;
#endif

    stcunit__features.coverage =
    #ifdef __GCOV__
        1;
#else
            0;
#endif

    stcunit__features.stack_protector =
    #if defined(__SSP_ALL__)
        1;
#elif defined(__SSP_STRONG__)
            2;
#elif defined(__SSP__)
                3;
#else
                    0;
#endif
    stcunit__options.keep_logs = stcunit__getenv_boolean("STCUNIT_KEEP_LOGS");
    stcunit__options.verbose = stcunit__getenv_boolean("STCUNIT_VERBOSE");
    stcunit__options.workspace_dir[0] = '\0';
    const char *workspace_dir = getenv("STCUNIT_WORKSPACE_DIR");
    if (workspace_dir) {
        strncpy(stcunit__options.workspace_dir, workspace_dir, sizeof(stcunit__options.workspace_dir));
        stcunit__options.workspace_dir[sizeof(stcunit__options.workspace_dir) - 1] = '\0';
    }

    stcunit__options.backtrace = 0;
#if defined(STCUNIT__USE_BT_EXECINFO) || defined(STCUNIT__USE_BT_LIBBACKTRACE)
    stcunit__options.backtrace = stcunit__getenv_boolean("STCUNIT_BACKTRACE");
    if (stcunit__features.fortifiy_source && stcunit__options.backtrace) {
        fprintf(stderr,
     "warning: _FORTIFY_SOURCE=%d and STCUNIT_BACKTRACE is enabled.\n"
            "warning: To ensure meaningful backtrace output, please recompile with _FORTIFY_SOURCE=0\n"
            "         and without optimization (-g -O0)\n",
                stcunit__features.fortifiy_source);

        // Disable backtraces
        stcunit__options.backtrace = 0;
    }
#endif
}

static inline void stcunit__strip_ansi_codes(char *s) {
    char *src = s;
    char *dst = s;

    while (*src != '\0') {
        if (src[0] == STCUNIT__ANSI_CSI_ESC_1 && src[1] == STCUNIT__ANSI_CSI_ESC_2) {
            // skip preamble
            char *p = src + 2;

            // skip parameter byte range
            while (*p >= STCUNIT__ANSI_CSI_PARAM_LOW && *p <= STCUNIT__ANSI_CSI_PARAM_HIGH) {
                p++;
            }

            // skip intermediate byte range
            while (*p >= STCUNIT__ANSI_CSI_INTR_LOW && *p <= STCUNIT__ANSI_CSI_INTR_HIGH) {
                p++;
            }

            // check final command byte
            if (*p >= STCUNIT__ANSI_CSI_FINAL_LOW && *p <= STCUNIT__ANSI_CSI_FINAL_HIGH) {
                // jump src to after the final byte
                src = p + 1;
                continue;
            }
        }
        // copy in place
        *dst++ = *src++;
    }
    *dst = '\0';
}

/**
 * Returns the length of a character array, ignoring ANSI terminal control codes
 * @param s character array to tally
 * @return total characters
 */
static inline size_t stcunit__strlen_sans_ansi_codes(const char *s) {
    size_t count = 0;

    while (*s != '\0') {
        if (s[0] == STCUNIT__ANSI_CSI_ESC_1 && s[1] == STCUNIT__ANSI_CSI_ESC_2) {
            const char *p = s;
            s += 2;

            while (*s >= STCUNIT__ANSI_CSI_PARAM_LOW && *s <= STCUNIT__ANSI_CSI_PARAM_HIGH) {
                s++;
            }
            while (*s >= STCUNIT__ANSI_CSI_INTR_LOW && *s <= STCUNIT__ANSI_CSI_INTR_HIGH) {
                s++;
            }

            if (*s >= STCUNIT__ANSI_CSI_FINAL_LOW && *s <= STCUNIT__ANSI_CSI_FINAL_HIGH) {
                s++;
                continue;
            }

            s = p;
        }

        count++;
        s++;
    }

    return count;
}

static inline int stcunit__is_ansi_and_empty(const char *s) {
    if (strrchr(s, '\n') == NULL) {
        const size_t logical_len = stcunit__strlen_sans_ansi_codes(s);
        if (logical_len == 0) {
            return 1;
        }
    }
    return 0;
}

/**
 * Write a hexdump to a stream up to maxlen
 * @param stream pointer to open FILE
 * @param data pointer to data
 * @param maxlen number of bytes to read
 */
static inline void stcunit__hexdump(FILE *stream, const void *data, const size_t maxlen) {
    const unsigned char *bytes = data;
    const size_t bytes_per_line = 16;

    for (size_t i = 0; i < maxlen; i += bytes_per_line) {
        size_t bytes_count;
        if (maxlen - i < bytes_per_line) {
            bytes_count = maxlen - i;
        } else {
            bytes_count = bytes_per_line;
        }

        // print offset
        fprintf(stream, "%08zx  ", i);
        for (size_t j = 0; j < bytes_per_line; ++j) {
            if (j < bytes_count) {
                // print byte
                fprintf(stream, "%02x ", bytes[i + j]);
            } else {
                // print padding
                fprintf(stream, "   ");
            }

            if (j == (bytes_per_line - 1) / 2) {
                // pad center of output
                fprintf(stream, " ");
            }
        }

        fprintf(stream, " ");
        for (size_t j = 0; j < bytes_count; ++j) {
            const unsigned char c = bytes[i + j];
            fputc(isprint(c) ? c : '.', stream);
        }
        fprintf(stream, "\n");
    }
}
/**
 *
 * @param redirect stcunit_io_redirect structure
 * @param unit_name name of current test
 * @param logdir path where log is stored
 * @param logfile name of log file
 */
static inline void stcunit__io_redirect_init(struct stcunit__io_redirect *redirect, const char *unit_name, const char *logdir, const char *logfile) {
    redirect->fd_stdout = -1;
    redirect->fd_stderr = -1;
    snprintf(redirect->unit_suite, sizeof(redirect->unit_suite), "%s", TEST_SUITE_NAME);
    snprintf(redirect->unit_name, sizeof(redirect->unit_name), "%s", unit_name);
    const int len = snprintf(redirect->filename, sizeof(redirect->filename), "%s/%s", logdir, logfile);
    if (len > (int) sizeof(redirect->filename)) {
        exit(EXIT_FAILURE);
    }
}

/**
 * Redirect stdout/stderr to a temporary file. Save file descriptors and file
 * name in stcunit__io_redirect structure.
 * @param redirect stcunit_io_redirect structure
 * @return 0 on success
 */
static inline int stcunit__io_redirect_output(struct stcunit__io_redirect *redirect) {
    if (strlen(redirect->filename) && stcunit__options.keep_logs == false) {
        remove(redirect->filename);
    }

    redirect->fd_stdout = dup(STDOUT_FILENO);
    if (redirect->fd_stdout < 0) {
        fprintf(stderr, "Unable to dup() stdout\n");
        return -1;
    }

    redirect->fd_stderr = dup(STDERR_FILENO);
    if (redirect->fd_stderr < 0) {
        close(redirect->fd_stdout);
        fprintf(stderr, "Unable to dup() stderr\n");
        return -1;
    }

    const int open_flags = O_RDWR | O_CREAT | O_TRUNC;
    const int fd = open(redirect->filename, open_flags, 0600);
    if (fd < 0) {
        fprintf(stderr, "Unable to open logfile: %s\n", redirect->filename);
        return -1;
    }

    fflush(stdout);
    fflush(stderr);

    if (dup2(fd, STDOUT_FILENO) < 0) {
        fprintf(stderr, "Unable to dup2() stdout to %s\n", redirect->filename);
        return -1;
    }
    if (dup2(fd, STDERR_FILENO) < 0) {
        fprintf(stderr, "Unable to dup2() stderr to %s\n", redirect->filename);
        return -1;
    }
    return close(fd);
}

/**
 * Restores stdout/stderr file descriptors in stcunit__io_redirect structure
 * @param redirect pointer to stcunit_io_redirect
 * @return 0 on success
 */
static inline int stcunit__io_redirect_output_restore(struct stcunit__io_redirect *redirect) {
    fflush(stdout);
    fflush(stderr);

    if (dup2(redirect->fd_stdout, STDOUT_FILENO) < 0) {
        fprintf(stderr, "Unable to restore stdout\n");
        return -1;
    }
    close(redirect->fd_stdout);
    redirect->fd_stdout = -1;

    if (dup2(redirect->fd_stderr, STDERR_FILENO) < 0) {
        fprintf(stderr, "Unable to restore stderr\n");
        return -1;
    }
    close(redirect->fd_stderr);
    redirect->fd_stderr = -1;

    return 0;
}

static inline void stcunit__io_redirect_cleanup(struct stcunit__io_redirect *redirect) {
    if (strlen(redirect->filename) && stcunit__options.keep_logs == false) {
        remove(redirect->filename);
    }
    *redirect->filename = '\0';
    *redirect->unit_name = '\0';
    *redirect->unit_suite = '\0';
}

static inline int stcunit__io_redirect_output_dump(struct stcunit__io_redirect *redirect) {
    fflush(stdout);
    fflush(stderr);
    FILE *fp = fopen(redirect->filename, "rb");
    if (!fp) {
        fprintf(stderr, "Unable to open log file: %s\n", redirect->filename);
        return -1;
    }

    char line[0x1000] = {0};
    if (TEST_VERBOSE()) {
        fprintf(stdout,
                STCUNIT__TERM_COLOR_BRIGHT_BLUE "  DUMP" STCUNIT__TERM_COLOR_RESET STCUNIT__TERM_COLOR_BRIGHT_WHITE
                " %s" STCUNIT__TERM_COLOR_RESET "\n",
                redirect->filename);
    }
    while (fgets(line, sizeof(line) - 1, fp) != NULL) {
        if (stcunit__is_ansi_and_empty(line)) {
            fprintf(stdout, "%s", line);
            continue;
        }
        fprintf(stdout, STCUNIT__TERM_COLOR_BRIGHT_BLUE "      " STCUNIT__TERM_COLOR_RESET " %s", line);
    }
    fclose(fp);

    return 0;
}

static inline struct stcunit__io_redirect stcunit__io_redirect_capture_start(const char *unit_name, const char *logdir, const char *logname) {
    struct stcunit__io_redirect redirect;
    stcunit__io_redirect_init(&redirect, unit_name, logdir, logname);
    stcunit__io_redirect_output(&redirect);
    return redirect;
}

static inline int stcunit__io_redirect_capture_stop(struct stcunit__io_redirect *redirect) {
    return stcunit__io_redirect_output_restore(redirect);
}

static inline int stcunit__test_throw(const int action, struct stcunit__io_redirect *redirect) {
    stcunit__stopwatch_end(&STCUNIT__UNIT_SW);

    int do_backtrace = stcunit__options.backtrace;
    const char *color;
    const char *action_msg;
    switch (action) {
        case STCUNIT__TEST_PASS:
            do_backtrace = 0;
            action_msg = "PASSED";
            color = STCUNIT__TERM_COLOR_GREEN;
            break;
        case STCUNIT__TEST_FAIL:
            action_msg = "FAILED";
            color = STCUNIT__TERM_COLOR_RED;
            break;
        case STCUNIT__TEST_SKIP:
            do_backtrace = 0;
            action_msg = "SKIPPED";
            color = STCUNIT__TERM_COLOR_YELLOW;
            break;
        case STCUNIT__TEST_ERROR:
            action_msg = "ERROR";
            color = STCUNIT__TERM_COLOR_RED;
            break;
        default:
            action_msg = "UNHANDLED ACTION";
            color = STCUNIT__TERM_COLOR_RED;
            break;
    }

    if (do_backtrace) {
        stcunit__backtrace_show("EXCEPTION");
    }

    stcunit__stopwatch_start(&STCUNIT__FIXTURE_TEARDOWN_SW);
    TEST_SUITE_FIXTURE_RUN(STCUNIT__FIXTURE_FUNC_TEARDOWN, redirect);
    stcunit__stopwatch_end(&STCUNIT__FIXTURE_TEARDOWN_SW);

    double elapsed_unit = stcunit__stopwatch_elapsed(&STCUNIT__UNIT_SW);
    double elapsed_fixture_setup = stcunit__stopwatch_elapsed(&STCUNIT__FIXTURE_SETUP_SW);
    double elapsed_fixture_teardown = stcunit__stopwatch_elapsed(&STCUNIT__FIXTURE_TEARDOWN_SW);
    double elapsed_total = elapsed_unit + elapsed_fixture_setup + elapsed_fixture_teardown;

    stcunit__io_redirect_output_restore(redirect);
    printf("%s%s%s (test: %0.2lfs; setup: %0.2lfs; teardown: %0.2lfs; total: %0.2lfs)\n" STCUNIT__TERM_COLOR_RESET, color,
        action_msg, STCUNIT__TERM_COLOR_RESET, elapsed_unit, elapsed_fixture_setup, elapsed_fixture_teardown, elapsed_total);
    stcunit__io_redirect_output_dump(redirect);

    return action;
}

/**
 * Return the length of a printf format specifier
 *
 * @param fmt pointer to an offset in a format string, starting at %
 * @return 0 = no format detected, 1 = unescaped %, >1 = length
 */
static inline size_t stcunit__get_format_length(const char *fmt) {
    //A printf format string takes the form of:
    //  [ flags  ][ width  ][ .precision ][ length ][ specifier ]
    //  [ len: 1 ][ len: n ][ len:n      ][ len:n  ][ len:<=3  ]

    // Justification and padding flags
    const char *fmt_flags = "-+#0";

    // Standard type specifiers, i.e. %d, %u
    const char *fmt_type_spec = "diuoxXfFeEgGaAcspn%";
    // >=C99 type specifiers, i.e. %zd, %zu
    const char *fmt_type_spec_extended = "hljztL";

    const char *pos = fmt;
    if (pos == NULL || *pos != '%' || *pos == '\0') {
        // Not a format spec
        return 0;
    }
    pos++;

    if (*pos == '%') {
        // An escaped percent sign: %%
        return 1;
    }

    for (size_t i = 0; i < strlen(fmt_flags); i++) {
        if (*pos == fmt_flags[i]) {
            pos++;
            // There can only be one flag
            break;
        }
    }

    if (isdigit((unsigned char) *pos)) {
        // Skip over the width field
        while (isdigit((unsigned char) *pos)) {
            pos++;
        }
    }

    if (*pos == '.') {
        // Skip over the precision field
        pos++;
        while (*pos == '*' || isdigit((unsigned char) *pos)) {
            pos++;
        }
    }

    for (size_t i = 0; i < strlen(fmt_type_spec_extended); i++) {
        const char *specifier = &fmt_type_spec_extended[i];
        if (*pos == *specifier) {
            // Skip over specs added by C99 standard
            pos++;
            // handle (hh) signed char and (ll) long long
            if (*pos == 'h' || *pos == 'l') {
                pos++;
            }
        }
    }

    for (size_t i = 0; i < strlen(fmt_type_spec); i++) {
        const char *specifier = &fmt_type_spec[i];
        if (*pos == *specifier) {
            // Skip over standard specs
            pos++;
            break;
        }
    }

    // Return the length of the format spec
    return pos - fmt;
}

static inline int stcunit__vmsg(FILE *stream, const char *color, const char *prefix, const char *fmt, va_list ap) {
    va_list ap_copy;
    va_copy(ap_copy, ap);
    char *output = NULL;
    size_t fmt_invalid_count = 0;

    char *fmt_corrected = NULL;
    const char *psign = fmt;
    while ((psign = strstr(psign, "%")) != NULL) {
        const size_t invalid = stcunit__get_format_length(psign);
        // Find unescaped formatters, like errant percent signs (modulo in an assertion)
        if (invalid == 1) {
            fmt_invalid_count += invalid;
        }
        psign++;
    }

    // By default use the format string passed into this function
    const char *fmt_ = fmt;

    if (fmt_invalid_count) {
        // If changes are required to the format string do them here
        const size_t fmt_orig_len = strlen(fmt);
        const size_t fmt_corrected_len = fmt_orig_len + fmt_invalid_count;
        fmt_corrected = calloc(fmt_corrected_len + 1, sizeof(*fmt_corrected));
        if (!fmt_corrected) {
            fprintf(stream, "unable to allocate memory for corrected format string\n");
            exit(EXIT_FAILURE);
        }
        memcpy(fmt_corrected, fmt, fmt_orig_len + 1);
        psign = fmt_corrected;
        while ((psign = strstr(psign, "%")) != NULL && stcunit__get_format_length(psign) == 1) {
            char *next_char = (char *) psign + 1;
            if (*next_char == '%' || strpbrk(next_char, "")) {
                continue;
            }
            memmove(next_char + 1, next_char, strlen(next_char) + 1);
            *next_char = '%';
            next_char++;
            psign = next_char + 1;
        }
        fmt_ = fmt_corrected;
    }

    int output_len;
    if ((output_len = vasprintf(&output, fmt_, ap_copy)) < 0) {
        fprintf(stream, "%s format encoding error\n", __func__);
        free(fmt_corrected);
        return -1;
    }
    free(fmt_corrected);
    va_end(ap_copy);

    char *tokens = output;
    char *token;
    while ((token = strsep(&tokens, "\n")) != NULL) {
        if (strlen(token)) {
            fprintf(stream,
                STCUNIT__TERM_COLOR_BRIGHT_WHITE "%s" STCUNIT__TERM_COLOR_RESET "%s%s%s\n" STCUNIT__TERM_COLOR_RESET,
                    prefix && strlen(prefix) ? " " : "",
                    prefix && strlen(prefix) ? prefix : "",
                    color ? color : " ",
                    token);
            fprintf(stream, STCUNIT__TERM_COLOR_RESET);
        }
    }
    free(output);
    return output_len;
}

static inline int stcunit__msg(FILE *stream, const char *color, const char *prefix, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    const int len = stcunit__vmsg(stream, color, prefix, fmt, ap);
    va_end(ap);
    return len;
}


static inline void stcunit__stats_update(int *stats, const int result) {
    switch (result) {
        case STCUNIT__TEST_FAIL:
            stats[STCUNIT__TEST_FAIL]++;
            break;
        case STCUNIT__TEST_ERROR:
            stats[STCUNIT__TEST_ERROR]++;
            break;
        case STCUNIT__TEST_PASS:
            stats[STCUNIT__TEST_PASS]++;
            break;
        case STCUNIT__TEST_SKIP:
            stats[STCUNIT__TEST_SKIP]++;
            break;
        default:
            fprintf(stderr, "invalid result\n");
            break;
    }
}

static inline void stcunit__stats_show(const int *stats, const char *name) {
    size_t total_tests = 0;
    for (size_t i = 0; i < STCUNIT__TEST_STATS_ARRAY_MAX; i++) {
        total_tests += stats[i];
    }
    printf("\n");
    printf("%sREPORT%s %s%s%s\n", STCUNIT__TERM_COLOR_BRIGHT_BLUE, STCUNIT__TERM_COLOR_RESET, STCUNIT__TERM_COLOR_BRIGHT_WHITE,
           name, STCUNIT__TERM_COLOR_RESET);

    const int passed = stats[STCUNIT__TEST_PASS];
    const int failed = stats[STCUNIT__TEST_FAIL];
    const int skipped = stats[STCUNIT__TEST_SKIP];
    const int errored = stats[STCUNIT__TEST_ERROR];
    fprintf(stdout, "Completed in %0.2lfs\n\n", stcunit__stopwatch_elapsed(&STCUNIT__SUITE_SW));
    fprintf(stdout, "%d test%s passed, %d test%s failed, %d test%s errored, %d test%s skipped (%zu total)\n",
        passed, passed != 1 ? "s" : "",
        failed, failed != 1 ? "s" : "",
        errored, errored != 1 ? "s" : "",
        skipped, skipped != 1 ? "s" : "",
        total_tests);
}

static inline char **stcunit__file_as_array(const char *filename, size_t *lines_count) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        return NULL;
    }

    size_t used = 0;
    size_t alloc = STCUNIT__TEST_FILE_ARRAY_CHUNK;
    char **arr = calloc(alloc + 1, sizeof(*arr));
    if (!arr) {
        fclose(fp);
        return NULL;
    }

    size_t line_len = 0;
    char *line = NULL;
    while (getline(&line, &line_len, fp) != -1) {
        arr[used] = line;
        used++;
        line = NULL;

        if (used >= alloc) {
            alloc *= 2;
            char **tmp = realloc(arr, (alloc + 1) * sizeof(*arr));
            if (!tmp) {
                TEST_ARRAY_FREE(arr, used);
                free(line);
                line = NULL;
                fclose(fp);
                return NULL;
            }
            arr = tmp;
        }
        arr[used] = NULL;
    }
    free(line); // final pointer from getline needs to be freed
    line = NULL;

    *lines_count = used;
    fclose(fp);

    return arr;
}

/**
 * Find a substring in a file
 *
 * @param filename path to file
 * @param pattern a substring to match
 * @param range_start ignore lines before this line (zero-index, -1 for all)
 * @param range_end ignore lines after this line (zero-index, -1 for all)
 * @param result return the string containing the pattern (must be freed by caller)
 * @param result_lineno the line number where the pattern matched (zero-index)
 * @return 0 = not found, 1 = found, -1 = error
 */
static inline int stcunit__file_contains(const char *filename, const char *pattern, const ssize_t range_start,
                                     const ssize_t range_end, char **result, size_t *result_lineno) {
    size_t line_count = 0;
    char **lines = stcunit__file_as_array(filename, &line_count);
    if (!lines) {
        return -1;
    }

    for (ssize_t i = 0; i < (ssize_t) line_count; i++) {
        if (range_end >= 0 && i > range_end) {
            break;
        }
        if (range_start >= 0 && i < range_start) {
            continue;
        }
        const char *match = strstr(lines[i], pattern);
        if (match) {
            if (result) {
                *result = strdup(lines[i]);
                if (!*result) {
                    TEST_ARRAY_FREE(lines, line_count);
                    return -1;
                }
                if (result_lineno) {
                    *result_lineno = i;
                }
            }
            goto found;
        }
    }
    goto not_found;

found:
    TEST_ARRAY_FREE(lines, line_count);
    return 1;

not_found:
    if (result) {
        *result = NULL;
    }
    TEST_ARRAY_FREE(lines, line_count);
    return 0;
}

#endif // STCUNIT_H
