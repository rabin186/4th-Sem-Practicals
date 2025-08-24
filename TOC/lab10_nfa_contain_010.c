#include <stdio.h>
#include <string.h>

enum states { q0, q1, q2, qf };

// Update the set of active states for the NFA
void delta(int curr_states[], int *count, char ch) {
  int new_states[10], new_count = 0;

  for (int i = 0; i < *count; i++) {
    switch (curr_states[i]) {
    case q0:
      if (ch == '0')
        new_states[new_count++] = q1;
      if (ch == '1')
        new_states[new_count++] = q0;
      break;

    case q1:
      if (ch == '0')
        new_states[new_count++] = q1;
      if (ch == '1')
        new_states[new_count++] = q2;
      break;

    case q2:
      if (ch == '0')
        new_states[new_count++] = qf;
      if (ch == '1')
        new_states[new_count++] = q0;
      break;

    case qf:
      new_states[new_count++] = qf; // stay final
      break;
    }
  }

  *count = new_count;
  for (int i = 0; i < new_count; i++)
    curr_states[i] = new_states[i];
}

int main() {
  char str[100];
  printf("Enter a binary string: ");
  scanf("%s", str);

  int curr_states[10];
  int count = 1;
  curr_states[0] = q0; // start state

  for (int i = 0; i < strlen(str); i++)
    delta(curr_states, &count, str[i]);

  // Check if qf is in the set at the END
  int accepted = 0;
  for (int i = 0; i < count; i++)
    if (curr_states[i] == qf)
      accepted = 1;

  if (accepted)
    printf("\nThe string %s is accepted (contains 010)\n", str);
  else
    printf("\nThe string %s isn't accepted\n", str);

  printf("\n-----------------------\n");
  printf("Programmed by Rabin Acharya.\n");

  return 0;
}
