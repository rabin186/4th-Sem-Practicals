#include <stdio.h>
#include <string.h>

enum states { q0, q1, qf, q_dead };
enum states delta(enum states, char);

int main() {
  char str[100];
  enum states current_state = q0;
  int i = 0;

  printf("Enter a binary string: ");
  scanf("%s", str);

  if (strlen(str) < 2) {
    printf("\nThe string %s isn't accepted: too short", str);
    return 0;
  }

  while (str[i] != '\0') {
    current_state = delta(current_state, str[i]);
    i++;
  }

  if (current_state == qf)
    printf("\nThe string %s is accepted", str);
  else
    printf("\nThe string %s isn't accepted", str);

  printf("\n-----------------------\n");
  printf("Programmed by Rabin Acharya.");
  return 0;
}

enum states delta(enum states s, char ch) {
  switch (s) {
  case q0:
    return (ch == '0') ? q1 : q_dead;
  case q1:
    return (ch == '1') ? qf : q_dead;
  case qf:
    return (ch == '0' || ch == '1') ? qf : q_dead;
  case q_dead:
    return q_dead;
  }
  return q_dead; // default fallback
}
