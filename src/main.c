#include <glib.h>
#include <parser.h>
#include <stdio.h>

/*
g_hash_table_insert(table, "city", "Toronto");
g_hash_table_insert(table, "age", "15");

char *city = g_hash_table_lookup(table, "city");
char *age = g_hash_table_lookup(table, "age");

g_print("Loaded from the hash table: %s - %s years\n", city, age);
*/

int main(void) {
  GHashTable *table = g_hash_table_new(g_str_hash, g_str_equal);
  GMainLoop *main_loop = g_main_loop_new(NULL, FALSE);

  g_hash_table_destroy(table);

  return 0;
}
