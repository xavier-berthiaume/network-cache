#include <glib.h>
#include <parser.h>

#define BUFFERSIZE 6

// Reads the first few chars of command until you reach a space or the length of
// the longest command (UNSET = 5 characters). Store these chars in a buffer and
// examine the buffer for a valid command
CacheCommand parse_command(const char *command) {
  g_debug("Parsing command: %s\n", command);
  int len = 0;
  char buffer[BUFFERSIZE];

  while (len < BUFFERSIZE - 1) {
    char c = command[len];

    if (c == ' ' || c == '\0') {
      break;
    }

    buffer[len++] = c;
  }

  buffer[len] = '\0'; // Null terminate the string
  g_debug("Data in command buffer: %s\n", buffer);

  if (g_ascii_strcasecmp(buffer, "GET") == 0) {
    return GET;
  } else if (g_ascii_strcasecmp(buffer, "SET") == 0) {
    return SET;
  } else if (g_ascii_strcasecmp(buffer, "UNSET") == 0) {
    return UNSET;
  }

  return ERROR;
}
