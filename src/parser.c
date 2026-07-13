#include <glib.h>
#include <parser.h>

#define COMMANDBUFFERSIZE 6
#define KEYBUFFERSIZE 64
#define VALUEBUFFERSIZE 2048

CacheCommand parse_command(GString *input) {
  g_debug("Parsing input for command: %s\n", input->str);
  int len = 0;
  char buffer[COMMANDBUFFERSIZE];

  while (len < COMMANDBUFFERSIZE - 1) {
    char c = input->str[len];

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

GString *parse_key(GString *input) {
  if (!input || !input->str) {
    g_warning("Parsing failed: NULL input");
    return NULL;
  }

  g_debug("Parsing input for key: %s", input->str);

  int key_start = 0;
  char buffer[KEYBUFFERSIZE];
  char c;

  while ((c = input->str[key_start]) != ' ' && c != '\0') {
    key_start++;
  }

  if (c == '\0') {
    g_warning("Parsing failed: no space found in input");
    return NULL;
  }

  key_start++;

  int len = 0;
  while (len < KEYBUFFERSIZE - 1) {
    c = input->str[key_start + len];

    if (c == ' ' || c == '\0') {
      break;
    } else if (!g_ascii_isalpha(c)) {
      g_warning("Parsing failed for key: non-alpha char found: '%c'", c);
      return NULL;
    }

    buffer[len++] = c;
  }

  char next_char = input->str[key_start + len];
  if (next_char != ' ' && next_char != '\0') {
    g_warning("Parsing failed: key too long (max %d chars)", KEYBUFFERSIZE - 1);
    return NULL;
  }

  buffer[len] = '\0';
  g_debug("Data in key buffer: %s", buffer);

  return g_string_new(buffer);
}

GString *parse_value(GString *input) {
  if (!input || !input->str) {
    g_warning("Parsing failed: NULL input");
    return NULL;
  }

  g_debug("Parsing input for value: %s", input->str);

  int value_start = 0;
  char buffer[VALUEBUFFERSIZE];
  char c;

  for (int i = 0; i < 2; i++) {
    while ((c = input->str[value_start]) != ' ' && c != '\0') {
      value_start++;
    }

    if (c == '\0') {
      g_warning("Parsing failed: no space found in input");
      return NULL;
    }

    value_start++;
  }

  int len = 0;
  while (len < KEYBUFFERSIZE - 1) {
    c = input->str[value_start + len];

    if (c == ' ' || c == '\0') {
      break;
    } else if (!g_ascii_isalpha(c)) {
      g_warning("Parsing failed for key: non-alpha char found: '%c'", c);
      return NULL;
    }

    buffer[len++] = c;
  }

  char next_char = input->str[value_start + len];
  if (next_char != ' ' && next_char != '\0') {
    g_warning("Parsing failed: key too long (max %d chars)",
              VALUEBUFFERSIZE - 1);
    return NULL;
  }

  buffer[len] = '\0';
  g_debug("Data in key buffer: %s", buffer);

  return g_string_new(buffer);
}
