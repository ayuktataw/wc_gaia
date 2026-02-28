#ifndef HILLMAN_WORD_COUNT
#define HILLMAN_WORD_COUNT

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <locale.h>
#include <poll.h>
#include <unistd.h>
struct st_options
{
	bool CHARACTERS;
	bool WORDS;
	bool LINES;
	bool ALL;
};
struct st_result{
	int CHARACTER_COUNT;
	int WORD_COUNT;
	int LINE_COUNT;
};
bool fn_stdin_has_data();
void fn_read_data_from_file(char **, int);
void fn_read_data_from_stdin();
void fn_execute_count(char *);
void fn_inteprete_options( char ** argv, int argc);
bool contained_in(char c, char * st);
void fn_process_options( char * option );
int fn_count_characters(char * buffer);
int fn_count_words(char * buffer);
int fn_count_lines(char * buffer);
void fn_display_result(char ** argv, int argc);
#include <stdbool.h>
//global options struct declaration
extern struct st_options opts;
extern struct st_result res;
#endif
