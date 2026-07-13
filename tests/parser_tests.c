#include <glib.h>
#include <parser.h>

int main(void) {
  GString *s1 = g_string_new("asdlfkjadlfkjldsjalsdkfjalsjfasd");
  GString *s2 = g_string_new("");
  GString *s3 = g_string_new("a");
  GString *s4 = g_string_new("GET data");
  GString *s5 = g_string_new("get data");
  GString *s6 = g_string_new("gEt data");
  GString *s7 = g_string_new("SET data testing");
  GString *s8 = g_string_new("set data testing");
  GString *s9 = g_string_new("sEt data testing");
  GString *s10 = g_string_new("UNSET data");
  GString *s11 = g_string_new("unset data");
  GString *s12 = g_string_new("UnSeT data");

  // parse_command tests
  g_assert_cmpint(ERROR, ==,
                  parse_command(s1)); // Expecting ERROR
  g_assert_cmpint(ERROR, ==,
                  parse_command(s2)); // Expecting ERROR
  g_assert_cmpint(ERROR, ==,
                  parse_command(s3)); // Expecting ERROR

  g_assert_cmpint(GET, ==, parse_command(s4));
  g_assert_cmpint(GET, ==, parse_command(s5));
  g_assert_cmpint(GET, ==, parse_command(s6));

  g_assert_cmpint(SET, ==, parse_command(s7));
  g_assert_cmpint(SET, ==, parse_command(s8));
  g_assert_cmpint(SET, ==, parse_command(s9));

  g_assert_cmpint(UNSET, ==, parse_command(s10));
  g_assert_cmpint(UNSET, ==, parse_command(s11));
  g_assert_cmpint(UNSET, ==, parse_command(s12));

  // parse_key tests
  GString *result = parse_key(s1);
  g_assert_null(result);
  g_string_free(result, TRUE);

  result = parse_key(s2);
  g_assert_null(result);
  g_string_free(result, TRUE);

  result = parse_key(s3);
  g_assert_null(result);
  g_string_free(result, TRUE);

  result = parse_key(s4);
  g_assert_cmpstr("data", ==, result->str);
  g_string_free(result, TRUE);

  result = parse_key(s5);
  g_assert_cmpstr("data", ==, result->str);
  g_string_free(result, TRUE);

  result = parse_key(s6);
  g_assert_cmpstr("data", ==, result->str);
  g_string_free(result, TRUE);

  result = parse_key(s7);
  g_assert_cmpstr("data", ==, result->str);
  g_string_free(result, TRUE);

  result = parse_key(s8);
  g_assert_cmpstr("data", ==, result->str);
  g_string_free(result, TRUE);

  result = parse_key(s9);
  g_assert_cmpstr("data", ==, result->str);
  g_string_free(result, TRUE);

  result = parse_key(s10);
  g_assert_cmpstr("data", ==, result->str);
  g_string_free(result, TRUE);

  result = parse_key(s11);
  g_assert_cmpstr("data", ==, result->str);
  g_string_free(result, TRUE);

  result = parse_key(s12);
  g_assert_cmpstr("data", ==, result->str);
  g_string_free(result, TRUE);

  // parse_value tests
  result = parse_value(s1);
  g_assert_null(result);
  g_string_free(result, TRUE);

  result = parse_value(s7);
  g_assert_cmpstr("testing", ==, result->str);
  g_string_free(result, TRUE);

  result = parse_value(s8);
  g_assert_cmpstr("testing", ==, result->str);
  g_string_free(result, TRUE);

  result = parse_value(s9);
  g_assert_cmpstr("testing", ==, result->str);
  g_string_free(result, TRUE);

  // Free strings
  g_string_free(s1, TRUE);
  g_string_free(s2, TRUE);
  g_string_free(s3, TRUE);
  g_string_free(s4, TRUE);
  g_string_free(s5, TRUE);
  g_string_free(s6, TRUE);
  g_string_free(s7, TRUE);
  g_string_free(s8, TRUE);
  g_string_free(s9, TRUE);
  g_string_free(s10, TRUE);
  g_string_free(s11, TRUE);
  g_string_free(s12, TRUE);

  return 0;
}
