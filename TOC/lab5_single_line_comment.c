#include <stdio.h>
#include <string.h>

enum states { q0, q1, qf }; // no dead state
enum states delta(enum states, char);

int main() {
  char program[] = "int x = 10; // This is a number.\nreturn 0;";
  enum states current_state = q0;
  int i = 0, comment_start = -1;

  while (program[i] != '\0') {
    current_state = delta(current_state, program[i]);

    if (current_state == qf && comment_start == -1) {
      comment_start = i - 1; // first '/'
    }

    // Stop at newline to only capture single-line comment
    if (current_state == qf && program[i] == '\n') {
      program[i] = '\0'; // terminate string at newline
      break;
    }
    i++;
  }

  if (comment_start != -1) {
    printf("Comment found: %s\n", &program[comment_start]);
  } else {
    printf("No single-line comment found.\n");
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
    return (ch == '/') ? qf : q0;
  case qf:
    return qf; // stay in comment state
  }
  return q0; // fallback
}
