#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <unistd.h>  /* for mkstemp, unlink */
#include "hillman_wc.h"

/* helper to reset globals between tests */
static void reset_globals(void) {
    opts.CHARACTERS = false;
    opts.WORDS = false;
    opts.LINES = false;
    opts.ALL = true;
    res.CHARACTER_COUNT = 0;
    res.WORD_COUNT = 0;
    res.LINE_COUNT = 0;
}

static void test_count_functions(void) {
    assert(fn_count_characters("hello") == 5);
    assert(fn_count_characters("\n") == 1);

    assert(fn_count_words("one two   three") == 3);
    assert(fn_count_words("   leading") == 1);
    assert(fn_count_words("") == 0);
    assert(fn_count_words("  \n \t ") == 0);

    assert(fn_count_lines("a\n") == 1);
    assert(fn_count_lines("a\nb\n") == 2);
    assert(fn_count_lines("no newline") == 1);
    assert(fn_count_lines("") == 0);
}

static void test_option_parsing(void) {
    char *argv1[] = {"wc", "-l"};
    fn_inteprete_options(argv1, 2);
    assert(opts.LINES == true && opts.WORDS == false && opts.CHARACTERS == false && opts.ALL == false);
    reset_globals();

    char *argv2[] = {"wc", "-wl"};
    fn_inteprete_options(argv2, 2);
    assert(opts.LINES && opts.WORDS && !opts.CHARACTERS && !opts.ALL);
    reset_globals();

    /* single option string and filename */
    char *argv3[] = {"wc", "-c", "file.txt"};
    fn_inteprete_options(argv3, 3);
    assert(opts.CHARACTERS && !opts.WORDS && !opts.LINES && !opts.ALL);
    reset_globals();
}

static void test_execute_and_display(void) {
    /* calculate counts by executing lines and verify res */
    fn_execute_count("hello world\n");
    assert(res.WORD_COUNT == 2);
    assert(res.LINE_COUNT == 1);
    assert(res.CHARACTER_COUNT == 12); /* includes newline */
    reset_globals();

    /* when opts.ALL is true, display should show all three values */
    fn_execute_count("a b c\n");
    char *fake_argv[] = {"wc", "input.txt"};

    /* redirect stdout to a temporary named file */
    char tmpname[] = "/tmp/wc_testXXXXXX";
    int fd = mkstemp(tmpname);
    if(fd < 0){ perror("mkstemp"); exit(EXIT_FAILURE); }
    FILE *tmp = fdopen(fd, "w+");
    if(!tmp){ perror("fdopen"); exit(EXIT_FAILURE); }

    fflush(stdout);
    int saved = dup(fileno(stdout));
    dup2(fileno(tmp), fileno(stdout));

    fn_display_result(fake_argv, 2);

    fflush(stdout);
    dup2(saved, fileno(stdout));
    close(saved);

    rewind(tmp);
    char buf[128];
    fgets(buf, sizeof(buf), tmp);
    assert(strstr(buf, "input.txt") != NULL);
    fclose(tmp);
    unlink(tmpname);
    reset_globals();
}

int main(void) {
    test_count_functions();
    test_option_parsing();
    test_execute_and_display();
    printf("all tests passed\n");
    return 0;
}
