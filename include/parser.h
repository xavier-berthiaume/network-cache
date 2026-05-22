#ifndef PARSER_H
#define PARSER_H

typedef enum _CacheCommand { ERROR, GET, SET, UNSET } CacheCommand;

CacheCommand parse_command(const char *command);

#endif
