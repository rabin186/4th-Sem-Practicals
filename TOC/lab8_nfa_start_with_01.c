#include <stdio.h>
#include <string.h>

enum states { q0, q1, qf };

// Function to update the set of states for the NFA
void delta(int curr_states[], int *count, char ch) {
  int new_states[10], new_count = 0;

  for (int i = 0; i < *count; i++) {
    switch (curr_states[i]) {
    case q0:
      if (ch == '0')
        new_states[new_count++] = q1;
      break;

    case q1:
      if (ch == '1')
        new_states[new_count++] = qf;
      break;

    case qf:
      if (ch == '0' || ch == '1')
        new_states[new_count++] = qf;
      break;
    }
  }

  // Copy new states back to curr_states
  *count = new_count;
  for (int i = 0; i < new_count; i++) {
    curr_states[i] = new_states[i];
  }
}

int main() {
  char str[100];
  printf("Enter a binary string: ");
  scanf("%s", str);

  // current set of states
  int curr_states[10];
  int count = 1;
  curr_states[0] = q0; // start state

  for (int i = 0; i < strlen(str); i++) {
    delta(curr_states, &count, str[i]);
  }

  // Check if qf is in the set
  int accepted = 0;
  for (int i = 0; i < count; i++) {
    if (curr_states[i] == qf) {
      accepted = 1;
      break;
    }
  }

  if (accepted)
    printf("\nThe string %s is accepted\n", str);
  else
    printf("\nThe string %s isn't accepted\n", str);

  printf("\n------------------------------\n");
  printf("Programmed By Rabin Acharya.");
  return 0;
}
