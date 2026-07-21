#include "glib.h"
#include "glibconfig.h"
#include "utils.h"
#include <network.h>
#include <string.h>

gboolean on_client_connect(GThreadedSocketService *service,
                           GSocketConnection *connection,
                           GSocketListener *listener, gpointer user_data) {
  AppContext *context = (AppContext *)user_data;
  GInputStream *input_stream;
  GOutputStream *output_stream;
  gchar buffer[4096];
  gsize bytes_read;

  input_stream = g_io_stream_get_input_stream(G_IO_STREAM(connection));
  output_stream = g_io_stream_get_output_stream(G_IO_STREAM(connection));

  const gchar *message =
      "Welcome to network cache. Store and retrieve key-indexed data using the "
      "GET, SET, and UNSET commands. HELP will print more details. QUIT to "
      "disconnect.\n";

  g_output_stream_write_all(output_stream, message, strlen(message), NULL, NULL,
                            NULL);

  // This is the section that handles the actual task of managing data that's
  // receieved
  while (TRUE) {
    bytes_read =
        g_input_stream_read(input_stream, buffer, sizeof(buffer), NULL, NULL);

    if (bytes_read <= 0)
      break;

    g_debug("%d bytes read:\n%s\n", (int)bytes_read, buffer);
    remove_cr(buffer, bytes_read);

    // Do your action with the message
    // process_command will have to be responsible for deleting the passed
    // GString
    GString *ret_value = context->process_input(g_string_new(buffer));
    if (strcmp(ret_value->str, "") == 0) {
      g_string_free(ret_value, TRUE);
      break;
    }

    g_string_append(ret_value, "\n");
    g_output_stream_write_all(output_stream, ret_value->str, ret_value->len,
                              NULL, NULL, NULL);

    g_string_free(ret_value, TRUE);
  }

  return TRUE;
}
