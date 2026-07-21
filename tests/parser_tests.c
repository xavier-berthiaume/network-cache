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

  GString *s13 =
      g_string_new("SET data This is a super long sentence including a lot of "
                   "spaces but should work without issue since spaces are "
                   "allowed in the [value] section of the command string.");
  GString *s14 = g_string_new(
      "SET data The clock on the wall had stopped at 11:47, but no one in the "
      "room seemed to notice or care. Outside, the rain fell in sheets so "
      "thick that the streetlights looked like blurred candles through the wet "
      "glass. Inside, the air was heavy with the smell of old paper, dust, and "
      "the faint sweetness of dried lavender from a sachet tucked behind a row "
      "of encyclopedias. A single desk lamp cast a warm cone of light over a "
      "wooden surface scarred with ink stains and the ghost of a coffee ring. "
      "On that desk lay an open notebook, its pages filled with cramped "
      "handwriting that slanted leftward, as if the words themselves were "
      "trying to lean away from the edge of the page. The writer had paused "
      "mid‑sentence, the pen still resting in the crease of the spine, a small "
      "blot of ink growing slowly into a tiny blue moon. Through the window, "
      "the branches of an old oak tree scraped against the glass in a rhythm "
      "that mimicked a heartbeat—slow, patient, slightly irregular. A train "
      "whistle sounded in the distance, long and mournful, carrying across the "
      "wet fields like a memory of someone leaving. The writer reached out and "
      "touched the cold windowpane, tracing a line through the condensation, "
      "drawing a path that led nowhere. For a long moment, nothing moved "
      "except the falling rain and the shifting shadows cast by the flickering "
      "lamp. Then, without warning, the power cut out, plunging the room into "
      "absolute darkness. The only sound was the rain, now louder, now closer, "
      "as if it had stepped through the walls to sit beside the desk. The "
      "writer did not reach for a candle or a phone. Instead, they closed "
      "their eyes and listened to the storm, counting the seconds between each "
      "flash of lightning that never came. It was a strange kind of peace, the "
      "kind that only arrives when all the clocks are wrong and all the plans "
      "have dissolved into water. They remembered a line from a poem read "
      "years ago, about a traveler who stops in a forest on the quietest night "
      "of the year, and how the snow falls so softly that even the trees "
      "forget to creak. That was this moment, but with rain instead of snow, "
      "and with the weight of a half‑written letter that would never be "
      "mailed. The letter was addressed to a city that no longer existed on "
      "any map, to a person whose name they had started to forget on purpose. "
      "Each word in that notebook was a step backward, a rewind of the tape of "
      "their own life, played at half‑speed so that every syllable stretched "
      "into a sigh. They had written about the summer they spent by the sea, "
      "the taste of salt on their lips, the way the gulls cried like rusty "
      "hinges, and the day they watched a ship sink so slowly that it seemed "
      "to bow to the horizon before vanishing. They wrote about the autumn "
      "when all the leaves fell in a single night, leaving the trees bare and "
      "ashamed. They wrote about a dog that used to wait by the gate, even "
      "after the gate was taken down. And now, in the dark, with the rain "
      "pounding a morse code on the roof, they understood that length was not "
      "about counting words but about letting each one breathe long enough to "
      "change shape. So they picked up the pen again, though they could not "
      "see the page, and they wrote by feel—curves and lines, loops and "
      "dots—trusting that the ink would find its way. The storm would pass, "
      "the power would return, and the clock would resume its false authority. "
      "But for this single, stretched‑out breath of time, there was only the "
      "rain, the dark, and the slow, deliberate act of adding one more "
      "character after another, until the count reached exactly two thousand "
      "and forty‑nine—no more, no less—and then, with a final period, they "
      "stopped.");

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

  result = parse_value(s13);
  g_assert_cmpstr("This is a super long sentence including a lot of "
                  "spaces but should work without issue since spaces are "
                  "allowed in the [value] section of the command string.",
                  ==, result->str);
  g_string_free(result, TRUE);

  result = parse_value(s14);
  g_assert_null(result);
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
  g_string_free(s13, TRUE);
  g_string_free(s14, TRUE);

  return 0;
}
