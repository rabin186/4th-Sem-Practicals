#include <stdio.h>
#include <string.h>
void find_prefix(char string[]);
void find_suffix(char string[]);
void find_substring(char string[]);

int main() {
  char string[20];
  printf("Enter a string: ");
  scanf("%s", string);

  printf("\nPrefixes of the string %s are: ", string);
  find_prefix(string);
  printf("\nSuffixes of the string %s are: ", string);
  find_suffix(string);
  printf("\nSub-string of the string %s are: ", string);
  find_substring(string);
  printf("\n-----------------------\n");
  printf("Programmed by Rabin Acharya.");
  return 0;
}

void find_prefix(char string[]) {
  int i, k;
  char prefix[20];
  for (i = strlen(string); i >= 0; i--) {
    for (k = 0; k < i; k++) {
      prefix[k] = string[k];
    }
    prefix[k] = '\0';
    printf("\n%s", prefix);
  }
}

void find_suffix(char string[]) {
  int i, k, l;
  char suffix[20];
  for (i = 0; i <= strlen(string); i++) {
    l = i;
    for (k = 0; k < strlen(string); k++) {
      suffix[k] = string[l];
      l++;
    }
    suffix[k] = '\0';
    printf("\n%s", suffix);
  }
}

void find_substring(char string[]) {
  int i, k, l = 0;
  printf("\nEnter i and k for substring: ");
  scanf("%d%d", &i, &k);
  char substr[20];
  for (i = i - 1; i < k; i++) {
    substr[l] = string[i];
    l++;
  }
  substr[k] = '\0';
  printf("\n%s", substr);
}
