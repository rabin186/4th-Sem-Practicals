#include <stdio.h>
#include <string.h>

#define MAX 100

enum states { q0, q1, q2, q3, qf, qr };

int main() {
  char tape[MAX];
  int head = 0;
  enum states current_state = q0;

  printf("Enter a binary string: ");
  scanf("%s", tape);

  while (current_state != qf && current_state != qr) {
    switch (current_state) {
    case q0: // Look for 0 to replace with X
      if (tape[head] == '0') {
        tape[head] = 'X';
        head++;
        current_state = q1;
      } else if (tape[head] == 'Y' || tape[head] == 'X') {
        head++;
        current_state = q3;
      } else if (tape[head] == '\0') {
        current_state = qf; // all symbols processed
      } else {
        current_state = qr;
      }
      break;

    case q1: // Move right, look for first 1
      if (tape[head] == '0' || tape[head] == 'X') {
        head++;
        current_state = q1;
      } else if (tape[head] == '1') {
        tape[head] = 'Y';
        head--;
        current_state = q2;
      } else if (tape[head] == 'Y') {
        current_state = q1;
        head++;
      } else {
        current_state = qr;
      }
      break;

    case q2: // Move left to find the X
      if (tape[head] == '0' || tape[head] == '1' || tape[head] == 'Y') {
        current_state = q2;
        head--;
      } else if (tape[head] == 'X') {
        head++;
        current_state = q0;
      } else {
        current_state = qr;
      }
      break;
    case q3:
      if (tape[head] == 'Y') {
        current_state = q3;
        head++;
      } else if (tape[head] == '\0') {
        current_state = qf;
      } else {
        current_state = qr;
      }
      break;

    default:
      current_state = qr;
      break;
    }
  }

  if (current_state == qf)
    printf("String accepted.\n");
  else
    printf("String rejected.\n");

  printf("\n-----------------------\n");
  printf("Programmed By Rabin Acharya.");
  return 0;
}
