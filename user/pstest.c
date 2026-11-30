#include "kernel/types.h"
#include "kernel/pinfo.h"
#include "user/user.h"

int
main(void)
{
  struct pinfo buf[64];
  int n;

  // 1. fork 3 children: two sleep, one busy-waits briefly then exits
  for(int i = 0; i < 3; i++){
    int pid = fork();
    if(pid < 0){
      printf("fork failed\n");
      exit(1);
    }
    if(pid == 0){
      if(i < 2)
        pause(200);          // sleeping children
      else
        pause(50);
      exit(0);
    }
  }

  pause(10);                 // let the children start

  // 2. show them with ps
  printf("parent pid = %d\n", getpid());
  if(fork() == 0){
    char *argv[] = {"ps", 0};
    exec("ps", argv);
    exit(1);
  }
  wait(0);

  // 3. max smaller than the number of processes
  n = getprocs(buf, 2);
  printf("max=2   -> returned %d (expected 2)\n", n);

  // 4. max larger than the number of processes
  n = getprocs(buf, 64);
  printf("max=64  -> returned %d (the real count)\n", n);

  // 5. invalid arguments
  n = getprocs(buf, -1);
  printf("max=-1  -> returned %d (expected -1)\n", n);

  for(int i = 0; i < 3; i++)
    wait(0);
  exit(0);
}
