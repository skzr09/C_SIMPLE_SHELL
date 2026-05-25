#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define _GNU_SOURCE
// To make getline available on some systems (e.g., older glibc versions)

// read line from the shell
char *read_line();

// parse the line into arguments
char **parse_line(char *line);