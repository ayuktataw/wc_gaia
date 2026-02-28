#include "hillman_wc.h"
#include <ctype.h>  /* for isspace in word counting */

// single definition of global options struct
struct st_options opts = {false, false, false, true};
struct st_result res = {0,0,0} ;
bool fn_stdin_has_data()
{
	struct pollfd fds;
	fds.fd = STDIN_FILENO;
	fds.events = POLLIN;
	int status = poll(&fds,1,0);
	if(status < 0){
		perror("stdin");
		exit(EXIT_FAILURE);
	}else
	{
		if(status == 0){
			return false;
		}else
		{
			if(fds.revents & POLLIN) return true;
		}
	}
	return false;
}
void fn_read_data_from_file(char ** av, int ac)
{
    /* locate first non-option argument (filename) */
    int idx = 1;
    while(idx < ac && av[idx][0] == '-')
        idx++;

    if(idx >= ac) {
        fprintf(stderr, "no input file provided\n");
        exit(EXIT_FAILURE);
    }

    FILE *fp = fopen(av[idx], "r");
    if(fp == NULL){
        perror("file io");
        exit(EXIT_FAILURE);
    }

    char buffer[2046] = {0};
    while(fgets(buffer, sizeof(buffer) - 1, fp) != NULL)
    {
        fn_execute_count(buffer);
    }
}
void fn_read_data_from_stdin()
{

	char buffer[2046] = {0};
	while(fgets(buffer, 2045, stdin) != NULL)
	{
		fn_execute_count(buffer);
	}
}
void fn_execute_count(char * b)
{
	if(opts.CHARACTERS){
		res.CHARACTER_COUNT += fn_count_characters(b);
	}
	if(opts.WORDS){
		res.WORD_COUNT += fn_count_words(b);
	}
	if(opts.LINES){
		res.LINE_COUNT += fn_count_lines(b);
	}
	if(opts.ALL){
		res.CHARACTER_COUNT += fn_count_characters(b);
		res.WORD_COUNT += fn_count_words(b);
		res.LINE_COUNT += fn_count_lines(b);
	}
}
int fn_count_characters(char * buffer){
    /* count bytes until NUL; do not modify buffer */
    if(buffer == NULL) return 0;
    return (int)strlen(buffer);
}

int fn_count_words(char * buffer)
{
    if(buffer == NULL) return 0;
    int count = 0;
    bool inword = false;
    for(char *p = buffer; *p; p++){
        if(isspace((unsigned char)*p)){
            if(inword){
                count++;
                inword = false;
            }
        } else {
            inword = true;
        }
    }
    if(inword) count++;
    return count;
}
int fn_count_lines(char * buffer)
{
    if(buffer == NULL) return 0;
    int count = 0;
    for(char *p = buffer; *p; p++){
        if(*p == '\n') count++;
    }
    /* if buffer doesn't end with newline, treat last line? keep behaviour simple: fgets keeps newline except final line if no newline */
    if(buffer[0] != '\0' && buffer[strlen(buffer) - 1] != '\n')
        count++;
    return count;
}
void fn_inteprete_options(char ** argv, int argc)
{
	for(int i = 1; i < argc; i++)
	{
		if(argv[i] == NULL) continue;
		if(argv[i][0] == '-')
		{
			fn_process_options(argv[i]);
		}
		else
		{
			/* first non-option argument is treated as filename; stop parsing */
			break;
		}
	}
}
bool contained_in(char c, char * st){
	if(st == NULL) return false;
	for(int i = 0 ; st[i] != '\0'; i++)
	{
		if(st[i] == c) return true;
	}
	return false;
}
void fn_process_options( char * option )
{
	if(option == NULL) return;

	for(int i = 1; option[i] != '\0'; i++)
	{
		char ch = option[i];
		if(ch == 'c')
		{
			opts.CHARACTERS = true;
			opts.ALL = false;
		}
		else if(ch == 'w')
		{
			opts.WORDS = true;
			opts.ALL = false;
		}
		else if(ch == 'l')
		{
			opts.LINES = true;
			opts.ALL = false;
		}
		else
		{
			fprintf(stderr, "invalid option -%c\n", ch);
			exit(EXIT_FAILURE);
		}
	}
}
void fn_display_result( char ** argv , int argc )
{
    /* determine filename if any */
    const char *name = NULL;
    for(int i = 1; i < argc; i++){
        if(argv[i] && argv[i][0] != '-'){
            name = argv[i];
            break;
        }
    }

    bool first = true;
    if(opts.ALL){
        printf("%d %d %d", res.CHARACTER_COUNT, res.WORD_COUNT, res.LINE_COUNT);
        first = false;
    } else {
        if(opts.LINES){
            printf("%d", res.LINE_COUNT);
            first = false;
        }
        if(opts.WORDS){
            if(!first) putchar(' ');
            printf("%d", res.WORD_COUNT);
            first = false;
        }
        if(opts.CHARACTERS){
            if(!first) putchar(' ');
            printf("%d", res.CHARACTER_COUNT);
            first = false;
        }
    }
    if(name){
        if(!first) putchar(' ');
        printf("%s", name);
    }
    putchar('\n');
}	