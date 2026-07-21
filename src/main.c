#include "gio/gio.h"
#include "glibconfig.h"
#include <glib.h>
#include <network.h>
#include <parser.h>
#include <stdio.h>

#define PORT 9955

/*
g_hash_table_insert(table, "city", "Toronto");
g_hash_table_insert(table, "age", "15");

char *city = g_hash_table_lookup(table, "city");
char *age = g_hash_table_lookup(table, "age");

g_print("Loaded from the hash table: %s - %s years\n", city, age);
*/

/**
 * @brief Parses an input string and executes its command
 *
 * @param input The command to parse and execute
 * @return The returned [value] from the executed command.
 *
 * @warning parse_input will free the memory from input
 */
GString *parse_input(GString *input);

/**
 * @brief Executes a users GET command
 *
 * @param key The key to retrieve from the cache
 * @return The data stored at the keys hash
 */
static GString *execute_get(GString *key);

/**
 * @brief Executes a users SET command
 *
 * @param key The key to set in the table
 * @param value The value to set the key to
 */
static void execute_set(GString *key, GString *value);

/**
 * @brief Executes a users UNSET command
 *
 * @param key The key to unset in the table
 *
 * Internally works as an execute_set command, but with NULL for a value
 * @see execute_set()
 */
static void execute_unset(GString *key);

static void cleanup();

static void signal_handler(int sig);

static GMainLoop *loop = NULL;
static GHashTable *table = NULL;
static GSocketService *service = NULL;

int main(void) {
  AppContext context;
  context.process_input = parse_input;
  table = g_hash_table_new_full(g_str_hash, g_str_equal, g_free, g_free);
  service = g_threaded_socket_service_new(10);
  GError *error;

  if (!g_socket_listener_add_inet_port(G_SOCKET_LISTENER(service), PORT, NULL,
                                       &error)) {
    g_printerr("Failed to add port: %s\n", error->message);
    g_error_free(error);
    return 1;
  }

  g_signal_connect(service, "run", G_CALLBACK(on_client_connect), &context);
  loop = g_main_loop_new(NULL, FALSE);
  signal(SIGINT, signal_handler);
  signal(SIGTERM, signal_handler);

  g_main_loop_run(loop);

  cleanup();
  return 0;
}

void cleanup() {
  g_print("Cleaning up...\n");
  g_socket_service_stop(service);
  g_object_unref(service);
  g_main_loop_unref(loop);
  g_hash_table_destroy(table);
  g_print("Done cleaning up.\n");
}

GString *parse_input(GString *input) {
  GString *err_message = g_string_new("Error when parsing input");
  GString *ret_string = NULL;
  CacheCommand command;
  command = parse_command(input);
  GString *key = parse_key(input);
  GString *value = NULL;

  switch (command) {
  case GET:
    if (key == NULL) {
      g_string_append(err_message, " - Failed to parse [key]");
      goto cleanup;
    }

    ret_string = execute_get(key);

    if (!ret_string) {
      g_string_append(err_message, " - [key] is not set");
      goto cleanup;
    }
    break;

  case SET:
    value = parse_value(input);
    if (key == NULL) {
      g_string_append(err_message, " - Failed to parse [key]");
      goto cleanup;
    } else if (value == NULL) {
      g_string_append(err_message, " - Failed to parse [value]");
      goto cleanup;
    }

    execute_set(key, value);
    ret_string = g_string_new("SET [key] to 'value'");
    break;

  case UNSET:
    if (key == NULL) {
      g_string_append(err_message, " - Failed to parse [key]");
      goto cleanup;
    }

    execute_unset(key);
    ret_string = g_string_new("UNSET [key]");
    break;

  case HELP:
    ret_string =
        g_string_new("network_cache\nWritten by Xavier "
                     "Berthiaume\nUsage: [command] [key] [value]\nAvailable "
                     "commands are GET, SET, UNSET, HELP, QUIT");
    break;

  case QUIT:
    ret_string = g_string_new("");
    break;

  default:
    g_string_append(err_message, " - Failed to parse [command]");
    goto cleanup;
  }

cleanup:
  g_string_free(input, TRUE);
  if (key)
    g_string_free(key, TRUE);
  if (value)
    g_string_free(value, TRUE);
  if (ret_string == NULL) {
    return err_message;
  }
  g_string_free(err_message, TRUE);
  return ret_string;
}

static GString *execute_get(GString *key) {
  gchar *value = g_hash_table_lookup(table, key->str);
  if (value) {
    return g_string_new(value);
  }
  return NULL;
}

static void execute_set(GString *key, GString *value) {
  g_hash_table_insert(table, g_strdup(key->str), g_strdup(value->str));
}

static void execute_unset(GString *key) {
  g_hash_table_remove(table, g_strdup(key->str));
}

static void signal_handler(int sig) {
  if (sig == SIGINT || sig == SIGTERM) {
    g_print("\nTerminating application\n");
    g_main_loop_quit(loop);
  }
}
