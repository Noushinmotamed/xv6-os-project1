#include "kernel/types.h"
#include "kernel/pinfo.h"
#include "user/user.h"

static char *st[] = {"UNUSED","USED","SLEEPING","RUNNABLE","RUNNING","ZOMBIE"};

static void
show(char *msg)
{
  struct pinfo buf[40];
  int n = getprocs(buf, 40);
  printf("\n=== %s (uptime %d) ===\n", msg, uptime());
  printf("PID\tSTATE\tQ\tWAIT\tBURST\n");
  for(int i = 0; i < n; i++)
    printf("%d\t%s\t%d\t%d\t%d\n", buf[i].pid, st[buf[i].state],
           buf[i].queue, buf[i].wait_ticks, buf[i].burst);
}
int
main(void)
{
  int bursts[4] = {20, 5, 10, 2};

  // blocker: holds the CPU in Q3 so the others have to wait
  if(fork() == 0){
    int s = uptime();
    volatile long x = 0;
    while(uptime() - s < 1000)
      x++;
    exit(0);
  }

  for(int i = 0; i < 4; i++){
    int pid = fork();
    if(pid < 0){
      printf("fork failed\n");
      exit(1);
    }
    if(pid == 0){
      int s = uptime();
      volatile long x = 0;
      while(uptime() - s < 20)      // short, equal work for all four
        x++;
      printf("child pid %d (burst %d) finished at uptime %d\n",
             getpid(), bursts[i], uptime());
      exit(0);
    }
    setsjf(pid, bursts[i], 100);    // confidence 100: strict SJF order
  }

  show("just started");
  for(int i = 0; i < 5; i++)
    wait(0);
  exit(0);
}
