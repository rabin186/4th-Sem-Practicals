#include <ctype.h>
#include <stdio.h>
#include <string.h>

enum states { q0, q1, q_dead };
enum states delta(enum states, char);

const char *keywords[] = {"int", "float",  "char", "if",    "else",    "while",
                          "for", "return", "void", "break", "continue"};
int keyword_count = sizeof(keywords) / sizeof(keywords[0]);

// Function to check keyword
int isKeyword(const char *str) {
  for (int i = 0; i < keyword_count; i++) {
    if (strcmp(str, keywords[i]) == 0)
      return 1;
  }
  return 0;
}

int main() {
  char str[100];
  printf("Enter a string: ");
  scanf("%s", str);
  enum states current_state = q0;
  for (int i = 0; str[i] != '\0'; i++) {
    current_state = delta(current_state, str[i]);
    if (current_state == q_dead)
      break;
  }
  if (current_state == q1) {
    if (isKeyword(str))
      printf("\"%s\" is a keyword.\n", str);
    else
      printf("\"%s\" is a valid identifier.\n", str);
  } else {
    printf("\"%s\" is NOT a valid identifier.\n", str);
  }

  printf("\n-----------------------\n");
  printf("Programmed by Rabin Acharya.");
  return 0;
}

enum states delta(enum states s, char ch) {
  switch (s) {
  case q0:
    return (isalpha(ch) || ch == '_') ? q1 : q_dead;
  case q1:
    return (isalnum(ch) || ch == '_') ? q1 : q_dead;
  default:
    return q_dead;
  }
}
