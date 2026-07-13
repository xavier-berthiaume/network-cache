#ifndef NETWORK_H
#define NETWORK_H

#include <gio/gio.h>
#include <glib.h>

#define PORT 9955

/**
 *
 */
gboolean on_client_connect(GThreadedSocketService *service,
                           GSocketConnection *connection,
                           GSocketListener *listener, gpointer user_data);

#endif
