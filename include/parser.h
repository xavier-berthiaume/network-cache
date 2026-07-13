#ifndef PARSER_H
#define PARSER_H

#include <glib.h>

typedef enum _CacheCommand { ERROR, GET, SET, UNSET } CacheCommand;

/**
 * @brief Parses the first argument from input
 *
 * Reads the first few chars of input until you reach a space or the length of
 * the longest command (UNSET = 5 characters). Store these chars in a buffer and
 * examine the buffer for a valid command
 *
 * @param input The full input string
 * @return CacheCommand representing the command
 * @see CacheCommand
 */
CacheCommand parse_command(GString *input);

/**
 * @brief Parses the second argument from input
 *
 * Skips the first chars of input until a space is reached. Then reads and
 * stores the next contiguous alphabetical string. If a non-alphabetical char is
 * found, the parser fails and returns a NULL value.
 *
 * @param input The full input string
 * @return A string containing only alphabetical characters or NULL
 *
 * @note The longest acceptable key name is 64 chars long
 */
GString *parse_key(GString *input);

/**
 *
 */
GString *parse_value(GString *input);

#endif
