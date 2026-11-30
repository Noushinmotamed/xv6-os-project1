#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  for(int i = 0; i < 3; i++){
    if(fork() == 0){
      volatile long x = 0;
      for(long j = 0; j < 300000000; j++)   // long busy work
        x += j;
      exit(0);
    }
  }
  for(int i = 0; i < 3; i++)
    wait(0);
  exit(0);
}
