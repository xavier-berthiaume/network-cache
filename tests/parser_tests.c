#include <glib.h>
#include <parser.h>

int main(void) {

  g_assert_cmpint(
      ERROR, ==,
      parse_command("asdlfkjadlfkjldsjalsdkfjalsjfasd")); // Expecting ERROR

  g_assert_cmpint(GET, ==, parse_command("GET data"));
  g_assert_cmpint(GET, ==, parse_command("get data"));
  g_assert_cmpint(GET, ==, parse_command("gEt data"));

  g_assert_cmpint(SET, ==, parse_command("SET data testing"));
  g_assert_cmpint(SET, ==, parse_command("set data testing"));
  g_assert_cmpint(SET, ==, parse_command("sEt data testing"));

  g_assert_cmpint(UNSET, ==, parse_command("UNSET data"));
  g_assert_cmpint(UNSET, ==, parse_command("unset data"));
  g_assert_cmpint(UNSET, ==, parse_command("UnSeT data"));

  return 0;
}
