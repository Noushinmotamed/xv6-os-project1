#include "kernel/types.h"
#include "kernel/pinfo.h"
#include "user/user.h"

#define MAXP 64

static char *states[] = {"UNUSED", "USED", "SLEEPING", "RUNNABLE", "RUNNING", "ZOMBIE"};

int
main(void)
{
  struct pinfo buf[MAXP];
  int n = getprocs(buf, MAXP);
  if(n < 0){
    printf("getprocs failed\n");
    exit(1);
  }
    printf("PID\tPPID\tSTATE\t\tSIZE\tQ\tWAIT\tBURST\tCONF\tNAME\n");
  for(int i = 0; i < n; i++)
    printf("%d\t%d\t%s\t%ld\t%d\t%d\t%d\t%d\t%s\n", buf[i].pid, buf[i].ppid,
           states[buf[i].state], buf[i].sz, buf[i].queue, buf[i].wait_ticks,
           buf[i].burst, buf[i].confidence, buf[i].name);
  exit(0);
}
