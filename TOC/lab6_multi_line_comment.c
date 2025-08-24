#include <stdio.h>
#include <string.h>

enum states { q0, q1, q2, q3, qf };
enum states delta(enum states, char);

int main() {
  // Program stored as a string
  char program[] = "int x = 10;/* This is a number\n and i am using multi line "
                   "comment.*/\nreturn 0;";
  enum states current_state = q0;
  int i = 0, comment_start = -1;

  while (program[i] != '\0') {
    current_state = delta(current_state, program[i]);

    if (current_state == q2 && comment_start == -1 && program[i - 1] == '*') {
      comment_start = i - 2;
    }

    // Stop at clossing of multiline comment
    if (current_state == qf) {
      program[i + 1] = '\0'; // terminate string at newline
      break;
    }
    i++;
  }

  if (comment_start != -1) {
    printf("Comment found: %s\n", &program[comment_start]);
  } else {
    printf("No multi-line comment found.\n");
  }

  printf("\n-----------------------\n");
  printf("Programmed by Rabin Acharya.");
  return 0;
}

enum states delta(enum states s, char ch) {
  switch (s) {
  case q0:
    return (ch == '/') ? q1 : q0;
  case q1:
    if (ch == '*')
      return q2;
    else if (ch == '/')
      return q1;
    else
      return q0;
  case q2:
    return (ch == '*') ? q3 : q2;
  case q3:
    if (ch == '*')
      return q3;
    else if (ch == '/')
      return qf;
    else
      return q2;
  case qf:
    return qf; // stay in comment state
  }
  return q0; // fallback
}
