#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "asserts.h"
// Necessary due to static functions in game.c
#include "game.c"

/* Look at asserts.c for some helpful assert functions */

int greater_than_forty_two(int x) { return x > 42; }

bool is_vowel(char c) {
  char *vowels = "aeiouAEIOU";
  for (int i = 0; i < strlen(vowels); i++) {
    if (c == vowels[i]) {
      return true;
    }
  }
  return false;
}

/*
  Example 1: Returns true if all test cases pass. False otherwise.
    The function greater_than_forty_two(int x) will return true if x > 42. False otherwise.
    Note: This test is NOT comprehensive
*/
bool test_greater_than_forty_two() {
  int testcase_1 = 42;
  bool output_1 = greater_than_forty_two(testcase_1);
  if (!assert_false("output_1", output_1)) {
    return false;
  }

  int testcase_2 = -42;
  bool output_2 = greater_than_forty_two(testcase_2);
  if (!assert_false("output_2", output_2)) {
    return false;
  }

  int testcase_3 = 4242;
  bool output_3 = greater_than_forty_two(testcase_3);
  if (!assert_true("output_3", output_3)) {
    return false;
  }

  return true;
}

/*
  Example 2: Returns true if all test cases pass. False otherwise.
    The function is_vowel(char c) will return true if c is a vowel (i.e. c is a,e,i,o,u)
    and returns false otherwise
    Note: This test is NOT comprehensive
*/
bool test_is_vowel() {
  char testcase_1 = 'a';
  bool output_1 = is_vowel(testcase_1);
  if (!assert_true("output_1", output_1)) {
    return false;
  }

  char testcase_2 = 'e';
  bool output_2 = is_vowel(testcase_2);
  if (!assert_true("output_2", output_2)) {
    return false;
  }

  char testcase_3 = 'i';
  bool output_3 = is_vowel(testcase_3);
  if (!assert_true("output_3", output_3)) {
    return false;
  }

  char testcase_4 = 'o';
  bool output_4 = is_vowel(testcase_4);
  if (!assert_true("output_4", output_4)) {
    return false;
  }

  char testcase_5 = 'u';
  bool output_5 = is_vowel(testcase_5);
  if (!assert_true("output_5", output_5)) {
    return false;
  }

  char testcase_6 = 'k';
  bool output_6 = is_vowel(testcase_6);
  if (!assert_false("output_6", output_6)) {
    return false;
  }

  return true;
}

/* Task 4.1 */

bool test_is_tail() {
    if (!assert_true("w is tail", is_tail('w'))) return false;
    if (!assert_true("a is tail", is_tail('a'))) return false;
    if (!assert_true("s is tail", is_tail('s'))) return false;
    if (!assert_true("d is tail", is_tail('d'))) return false;

    if (!assert_false("W not tail", is_tail('W'))) return false;
    if (!assert_false("W not tail", is_tail('W'))) return false;
    if (!assert_false("S not tail", is_tail('S'))) return false;
    if(!assert_false("D not tail", is_tail('D'))) return false;
    if (!assert_false("^ not tail", is_tail('^'))) return false;
    if (!assert_false("< not tail", is_tail('<'))) return false;
    if (!assert_false("v not tail", is_tail('v'))) return false;
    if (!assert_false("> not tail", is_tail('>'))) return false;
    if (!assert_false("* not tail", is_tail('*'))) return false;
    if (!assert_false("# not tail", is_tail('#'))) return false;
    if(!assert_false("space not tail", is_tail(' '))) return false;
    return true;

}

bool test_is_head() {
    const char *t = "WASDx", *f = "wasd^<v>*# ";
    for (int i = 0; t[i]; i++) if (!assert_true("head T", is_head(t[i]))) return false;
    for (int i = 0; f[i]; i++) if (!assert_false("head F", is_head(f[i]))) return false;
    return true;
}

bool test_is_snake() {
    const char *t = "wasd^<v>WASDx", *f="*# ";
    for (int i = 0; t[i]; i++) if (!assert_true("snake T", is_snake(t[i]))) return false;
    for (int i = 0; f[i]; i++) if (!assert_false("snake F", is_snake(f[i]))) return false;
    return true;
}

bool test_body_to_tail() {
    const char b[] = {'^', '<', 'v', '>'};
    const char t[] = {'w', 'a', 's', 'd'};
    for (int i = 0; i < 4; i++)
        if (!assert_equals_char("b2t", t[i], body_to_tail(b[i]))) return false;
    return true;
}

bool test_head_to_body() {
    const char h[] = {'W', 'A', 'S', 'D'};
    const char b[] = {'^', '<', 'v', '>'};
    for (int i = 0; i < 4; i++)
        if (!assert_equals_char("h2b", b[i], head_to_body(h[i]))) return false;
    return true;
}

bool test_get_next_row() {
    unsigned int r = 10;
    const char down[] = "vsS";
    const char up[] = "^wW";
    const char stay[] = "><aAdD*#";
    for (int i =0; down[i]; i++)
        if (!assert_equals_unsigned_int("row down", r+1, get_next_row(r, down[i]))) return false;
    for (int i = 0; up[i]; i++)
        if(!assert_equals_unsigned_int("row up", r-1, get_next_row(r, up[i]))) return false;
    for (int i = 0; stay[i]; i++) 
        if (!assert_equals_unsigned_int("row stay", r, get_next_row(r, stay[i]))) return false;
    return true;
}

bool test_get_next_col() {
    unsigned int c = 10;
    const char right[] = ">dD";
    const char left[] = "<aA";
    const char stay[] = "^vwsSWx*#";

    for (int i = 0; right[i]; i++)
        if (!assert_equals_unsigned_int("col right", c+1, get_next_col(c,right[i]))) return false;
    for (int i = 0; left[i]; i++)
        if (!assert_equals_unsigned_int("col left", c-1, get_next_col(c, left[i]))) return false;
    for (int i=0; stay[i]; i++)
        if (!assert_equals_unsigned_int("col stay", c, get_next_col(c, stay[i]))) return false;
    return true;
}

bool test_customs() {
  if (!test_greater_than_forty_two()) {
    printf("%s\n", "test_greater_than_forty_two failed.");
    return false;
  }
  if (!test_is_vowel()) {
    printf("%s\n", "test_is_vowel failed.");
    return false;
  }
  if (!test_is_tail()) {
    printf("%s\n", "test_is_tail failed");
    return false;
  }
  if (!test_is_head()) {
    printf("%s\n", "test_is_head failed");
    return false;
  }
  if (!test_is_snake()) {
    printf("%s\n", "test_is_snake failed");
    return false;
  }
  if (!test_body_to_tail()) {
    printf("%s\n", "test_body_to_tail failed");
    return false;
  }
  if (!test_head_to_body()) {
    printf("%s\n", "test_head_to_body failed");
    return false;
  }
  if (!test_get_next_row()) {
    printf("%s\n", "test_get_next_row failed");
    return false;
  }
  if (!test_get_next_col()) {
    printf("%s\n", "test_get_next_col failed");
    return false;
  }
  return true;
}

int main(int argc, char *argv[]) {
  init_colors();

  if (!test_and_print("custom", test_customs)) {
    return 0;
  }

  return 0;
}
