#ifndef UTILS_H
#define UTILS_H

#include <glib.h>

/**
 * @brief Removes the carriage return at the very end of a string.
 *
 * Will replace the carriage return at the end of a string by a string
 * termination character. Will not replace instances of carriage returns within
 * a string, only if it is the last character of the string.
 */
void remove_cr(gchar buffer[], int buffer_size);

#endif
