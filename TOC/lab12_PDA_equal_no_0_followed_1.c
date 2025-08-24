#include <stdio.h>
#include <string.h>

#define MAX 100

// PDA states
enum states { q0, q1, q2 };
enum states current_state;

// Stack
char stack[MAX];
int tos = -1;

// Stack operations
void push(char c) { stack[++tos] = c; }
char pop() { return stack[tos--]; }
char peek() { return stack[tos]; }

int delta(char symbol) {
  char top_symbol = peek();

  switch (current_state) {
  case q0:
    if (symbol == '0') {
      push('Z');
      push('0');
      current_state = q1;
      return 1;
    } else {
      return 0;
    }

  case q1:
    if (symbol == '0') {
      push('0');
      return 1;
    } else if (symbol == '1') {
      if (top_symbol == '0') {
        pop();
        current_state = q2;
        return 1;
      }
      return 0;
    }
    return 0;

  case q2:
    if (symbol == '1') {
      if (top_symbol == '0') {
        pop();
        return 1;
      }
      return 0;
    } else {
      return 0;
    }
  }
  return 0;
}

int main() {
  char input[100];
  printf("Enter a binary string: ");
  scanf("%s", input);
  current_state = q0;

  for (int i = 0; i < strlen(input); i++) {
    if (!delta(input[i])) {
      printf("Rejected\n");
      printf("\n-----------------------\n");
      printf("Programmed By Rabin Acharya.");
      return 0;
    }
  }

  if (current_state == q2 && tos == 0 && stack[tos] == 'Z') {
    printf("Accepted: equal number of 0's followed by 1's\n");
  } else {
    printf("Rejected\n");
  }
  printf("\n-----------------------\n");
  printf("Programmed By Rabin Acharya.");
  return 0;
}
