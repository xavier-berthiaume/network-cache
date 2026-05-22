#include <glib.h>
#include <parser.h>

int main(void) {

  GHashTable *table = g_hash_table_new(g_str_hash, g_str_equal);
  GMainLoop *main_loop = g_main_loop_new(NULL, FALSE);

  /*
  g_hash_table_insert(table, "city", "Toronto");
  g_hash_table_insert(table, "age", "15");

  char *city = g_hash_table_lookup(table, "city");
  char *age = g_hash_table_lookup(table, "age");

  g_print("Loaded from the hash table: %s - %s years\n", city, age);
  */

  g_print("Testing for ERROR\n");
  g_print("---------------\n");
  g_print("%d\n", parse_command("asdbavaskdvakjsdv"));

  g_print("Testing for GET\n");
  g_print("---------------\n");
  g_print("%d\n", parse_command("GET data"));

  g_print("Testing for SET\n");
  g_print("---------------\n");
  g_print("%d\n", parse_command("SET data laskdflasfjaldf"));

  g_print("Testing for UNSET\n");
  g_print("---------------\n");
  g_print("%d\n", parse_command("UNSET data"));

  g_hash_table_destroy(table);

  return 0;
}
