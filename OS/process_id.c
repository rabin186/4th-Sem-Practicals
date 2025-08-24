#include <stdio.h>
#include <unistd.h>
int main() {
  int pid;
  printf("Hello World!");
  printf("I am parent process ans my pid is: %d.\n", getpid());
  printf("Here i am before use of fork.\n");
  pid = fork();
  printf("Here i am after use of fork.\n");
  if (pid == 0)
    printf("I am child and my pid is: %d.\n", getpid());
  else
    printf("I am parent and my pid is: %d.\n", getpid());
}
