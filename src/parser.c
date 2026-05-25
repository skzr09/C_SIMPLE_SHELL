

/*******************************************************************************
 * parser.c - Simple shell input reader and tokenizer
 *
 * Description:
 *   This file provides functionality for reading a line of input from stdin
 *   and parsing it into an array of tokens suitable for command execution.
 ******************************************************************************/

#define _GNU_SOURCE
// To make getline available on some systems (e.g., older glibc versions)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/**
 * read_line - reads a line of input from stdin
 * Return: a pointer to the allocated string (caller must free)
 */
char *read_line() {

    // the function gives ownership of the allocated buffer
    // to the caller, must free() after

    char *line = NULL;
    size_t bufsize = 0;  // getline will allocate memory

    if (getline(&line, &bufsize, stdin) == -1) {
        if (feof(stdin)) {
            exit(0);  // Ctrl+D (EOF) exits shell
        } else {
            perror("read_line");
            exit(1);
        }
    }
    return line;  // caller must free(line)
}


/* parse_line - splits a line into tokens (arguments)
 * @line: the input line to parse
 * Return: an array of strings (char **), NULL-terminated (caller must free)
 */
char **parse_line(char *line) {
    // This function will split the input line into tokens (arguments)
    // and return an array of strings (char **), which is NULL-terminated.
    // The caller is responsible for freeing the memory allocated for the array.

    int bufsize = 64;  // initial buffer size for arguments
    int position = 0;
    char *token;

    // create an array of char* to hold the tokens (N bufsize tokens of size char*)
    // tokens -+---> [ char* , char* , ... ]
    char **tokens = malloc(bufsize * sizeof(char*));

    // check if malloc succeeded (malloc() returns NULL on failure)
    if (!tokens) {
        fprintf(stderr, "allocation error\n");
        exit(1);
    }

    // string tokenizer (split line into tokens based on delimiters " \t\r\n")
    token = strtok(line, " \t\r\n");  // split by whitespace

    while (token != NULL) {
        tokens[position++] = token;

        // printf("%d token: '%s'\n", position - 1, token);  // debug: print each token

        /*
        Example:
        myshell> myScript -l potatoes -a beef
        0 token: 'myScript'
        1 token: '-l'
        2 token: 'potatoes'
        3 token: '-a'
        4 token: 'beef'
        */

        // If we exceed the buffer size, reallocate
        if (position >= bufsize) {
            bufsize *= 2;
            tokens = realloc(tokens, bufsize * sizeof(char*));
            if (!tokens) {
                fprintf(stderr, "allocation error\n");
                exit(1);
            }
        }

        token = strtok(NULL, " \t\r\n");
    }
    tokens[position] = NULL;  // Null-terminate the array
    return tokens;  // caller must free(tokens)
}