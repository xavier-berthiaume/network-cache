#include "glib.h"
#include <utils.h>

int main(void) {

  GString *s1 = g_string_new("laskjflsdjflksajdlsd\r");
  remove_cr(s1->str, s1->len);

  g_assert_cmpstr(s1->str, ==, "laskjflsdjflksajdlsd");

  g_string_free(s1, TRUE);
  return 0;
}
