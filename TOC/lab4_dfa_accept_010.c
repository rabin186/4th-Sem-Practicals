#include <stdio.h>
#include <string.h>

enum states { q0, q1, q2, qf };
enum states delta(enum states, char);

int main() {
  char str[100];
  enum states current_state = q0;
  int i = 0;

  printf("Enter a binary string: ");
  scanf("%s", str);

  if (strlen(str) < 3) {
    printf("\nThe string %s isn't accepted: too short", str);
    return 0;
  }

  while (str[i] != '\0') {
    current_state = delta(current_state, str[i]);
    i++;
  }

  if (current_state == qf)
    printf("The string %s is accepted", str);
  else
    printf("The string %s isn't accepted", str);

  printf("\n-----------------------\n");
  printf("Programmed by Rabin Acharya.");
  return 0;
}

enum states delta(enum states s, char ch) {
  switch (s) {
  case q0:
    return (ch == '0') ? q1 : q0;
  case q1:
    return (ch == '1') ? q2 : q1;
  case q2:
    return (ch == '0') ? qf : q0;
  case qf:
    return qf;
  }
  return s; // default fallback
}
