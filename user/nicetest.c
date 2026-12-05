#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  int pid = getpid();

  printf("Current PID: %d\n", pid);

  printf("Set nice to 5: %d\n",
         setnice(pid, 5));

  printf("Set nice to -5: %d\n",
         setnice(pid, -5));

  printf("Invalid PID: %d\n",
         setnice(999999, 0));

  printf("Invalid nice (20): %d\n",
         setnice(pid, 20));

  printf("Invalid nice (-21): %d\n",
         setnice(pid, -21));

  exit(0);
}
