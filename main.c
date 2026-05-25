/*
 * main.c
 * Simple shell implementation
 * Main entry point for the shell program
 */

#include <stdio.h>
#include <stdlib.h>

#include "parser.h"
#include "execute.h"

// define global variable for debug
// #define DEBUG 1

int main()
{
    char *line;
    char **args;

    while (1) {
        printf("myshell> ");   // prompt
        line = read_line();    // read input

        if (line == NULL) {
            printf("\n");
            break;  // EOF (Ctrl+D)
        }

        args = parse_line(line);  // parse input

#ifdef DEBUG
        printf("Parsed arguments:\n");
        for (int i = 0; args[i] != NULL; i++) {
            printf("  args[%d]: '%s'\n", i, args[i]);
        }
#endif
        if (args[0] == NULL) {
            continue;
        }
        else {
            execute_command(args);  // execute command
        }

        free(line);  // free the line buffer
        free(args);  // free the arguments array

    }
    return 0;
}