#include <network.h>

gboolean on_client_connect(GThreadedSocketService *service,
                           GSocketConnection *connection,
                           GSocketListener *listener, gpointer user_data) {
  GInputStream *input_stream;
  GOutputStream *output_stream;
  gchar buffer[1024];
  gsize bytes_read;

  input_stream = g_io_stream_get_input_stream(G_IO_STREAM(connection));
  output_stream = g_io_stream_get_output_stream(G_IO_STREAM(connection));

  const gchar *message =
      "Welcome to network cache. Store and retrieve key-indexed data using the "
      "GET, SET, and UNSET commands.";

  g_output_stream_write_all(output_stream, message, strlen(message), NULL, NULL,
                            NULL);

  // This is the section that handles the actual task of managing data that's
  // receieved
  while (TRUE) {
    bytes_read =
        g_input_stream_read(input_stream, buffer, sizeof(buffer), NULL, NULL);

    if (bytes_read <= 0)
      break;

    g_output_stream_write(output_stream, buffer, (gsize)bytes_read, NULL, NULL);
  }

  return TRUE;
}
