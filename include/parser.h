/*******************************************************************************
 * parser.h
 *
 * Description:
 *   Header file for the parser functions.
 ******************************************************************************/

#ifndef PARSER_H
#define PARSER_H

// read line from the shell
char *read_line();

// parse the line into arguments
char **parse_line(char *line);

#endif // PARSER_H