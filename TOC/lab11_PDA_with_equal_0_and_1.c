#include <stdio.h>
#include <string.h>

#define MAX 100

enum states { q0, q1, q2 };
enum states current_state;

char stack[MAX];
int tos = -1;

void push(char c) {
  if (tos < MAX - 1) {
    stack[++tos] = c;
  }
}

char pop() {
  if (tos >= 0) {
    return stack[tos--];
  }
  return '\0';
}

char peek() {
  if (tos >= 0)
    return stack[tos];
  return '\0';
}

void delta(char symbol) {
  char top_symbol = peek();

  switch (current_state) {
  case q0:
    push('Z');
    current_state = q1;
    break;

  case q1:
    if (symbol == '0') {
      if (top_symbol == '1') {
        pop(); // cancel out 1
      } else {
        push('0');
      }
    } else if (symbol == '1') {
      if (top_symbol == '0') {
        pop(); // cancel out 0
      } else {
        push('1');
      }
    }
    break;

  case q2:
    break;
  }
}

int main() {
  char input[100];
  printf("Enter a binary string: ");
  scanf("%s", input);
  current_state = q0;

  // Transition from q0 to q1 (push Z)
  delta('e'); // epsilon move to q1

  for (int i = 0; i < strlen(input); i++) {
    delta(input[i]);
  }

  if (tos == 0 && stack[tos] == 'Z') {
    current_state = q2;
    printf("String accepted. Equal number of 0s and 1s.\n");
  } else {
    printf("String rejected.\n");
  }
  printf("\n-------------------------\n");
  printf("Prgrammed by Rabin Acharya.");
  return 0;
}
