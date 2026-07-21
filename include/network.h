#ifndef NETWORK_H
#define NETWORK_H

#include <gio/gio.h>
#include <glib.h>

#define PORT 9955

typedef struct {
  GString *(*process_input)(GString *input);
} AppContext;

/**
 * @brief Slot that is called when a client connects to the socket connection
 */
gboolean on_client_connect(GThreadedSocketService *service,
                           GSocketConnection *connection,
                           GSocketListener *listener, gpointer user_data);

#endif
