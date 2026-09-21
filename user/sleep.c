#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void sleep(int ticks)
{
  if (ticks < 0) {
    return;
  }
  pause(ticks);
}

int main(int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(2, "Usage: sleep ticks\n");
    exit(1);
  }
  int seconds = atoi(argv[1]);
  int ticks = seconds * 10; // Assuming 1 second = 100 ticks
  sleep(ticks);
  exit(0);
}

