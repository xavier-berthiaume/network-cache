#include <utils.h>

void remove_cr(gchar buffer[], int buffer_size) {
  while (buffer_size >= 0) {
    if (buffer[buffer_size] == '\r')
      buffer[buffer_size] = '\0';

    buffer_size--;
  }
}
