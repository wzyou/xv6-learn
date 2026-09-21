
#include "kernel/types.h"

#include "kernel/stat.h"
#include "user/user.h"

int getchar(int fd) {
  char c;
  if (read(fd, &c, 1) != 1) {
    return -1; // EOF or error
  }
  return c;
}
char const *const bundle = "-\r\t\n./,"; // Delimiters for separating numbers
void sixfive(int fd) {
  int c;
  char numstr[128];
  numstr[0] = '\0'; // Initialize numstr as an empty string
  while ((c = getchar(fd)) != -1) {
    // printf("%c\n", c);
    if (strchr(bundle, (char)c) != 0) {
      //   printf("%s\n", numstr);
      if (strlen(numstr) > 0) {
        int num = atoi(numstr);
        if ((num % 6 == 0 && num > 0) || (num % 5 == 0 && num > 0)) {
          printf("%d\n", num);
        }
      }
      //   numstr[0] = '\0'; // Reset numstr for the next number
      memset(numstr, 0, 128);
      continue;
    }
    numstr[strlen(numstr)] = (char)c; // Append character to numstr
  }

  if (strlen(numstr) > 0) {
    int num = atoi(numstr);
    if ((num % 6 == 0 && num > 0) || (num % 5 == 0 && num > 0)) {
      printf("%d\n", num);
    }
  }
  return;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(2, "Usage: sixfive filename ..\n");
    exit(1);
  }
  for (int i = 1; i < argc; i++) {
    int fd = open(argv[i], 0);
    if (fd < 0) {
      fprintf(2, "sixfive: cannot open %s\n", argv[i]);
      exit(1);
    }
    sixfive(fd);
    close(fd);
  }
  exit(0);
}