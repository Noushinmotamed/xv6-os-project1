#include "kernel/types.h"
#include "user/user.h"

#define WORKERS 2
#define TEST_TICKS 600

// Run two equal-duration CPU-bound tasks, with different nice values.
// On one CPU, nice=0 should do about 1024/335 times as much work as nice=5.
int
main(void)
{
  int gate[2];
  int nice_values[WORKERS] = {0, 5};
  int pids[WORKERS];
  char token = 'G';

  if (pipe(gate) < 0) {
    printf("cfstest: pipe failed\n");
    exit(1);
  }

  for (int i = 0; i < WORKERS; i++) {
    int pid = fork();
    if (pid < 0) {
      printf("cfstest: fork failed\n");
      exit(1);
    }
    if (pid == 0) {
      close(gate[1]);
      if (read(gate[0], &token, 1) != 1)
        exit(1);
      close(gate[0]);

      volatile uint64 counter = 0;
      int start = uptime();
      while (uptime() - start < TEST_TICKS) {
        for (int j = 0; j < 1024; j++)
          counter++;
      }
      printf("pid=%d nice=%d work=%ld\n", getpid(),
             nice_values[i], (long)counter);
      exit(0);
    }
    pids[i] = pid;
  }

  close(gate[0]);
  for (int i = 0; i < WORKERS; i++) {
    if (setnice(pids[i], nice_values[i]) < 0) {
      printf("cfstest: setnice failed for pid=%d\n", pids[i]);
      exit(1);
    }
  }
  for (int i = 0; i < WORKERS; i++) {
    if (write(gate[1], &token, 1) != 1) {
      printf("cfstest: gate write failed\n");
      exit(1);
    }
  }
  close(gate[1]);
  for (int i = 0; i < WORKERS; i++)
    wait(0);
  exit(0);
}
