#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h" 
// user.h already contains the definition of struct procinfo!

int
main(int argc, char *argv[])
{
  struct procinfo info; // This now uses the struct from user.h
  
  printf("PID\tState\tPrio\tRtime\n");
  
  // Loop through all possible PIDs
  for (int i = 1; i < 64; i++) {
      if (getprocinfo(i, &info) == 0 && info.state != 0) {
          printf("%d\t%d\t%d\t%d\n", info.pid, info.state, info.priority, info.rtime);
      }
  }
  exit(0);
}
/*
#include "kernel/types.h"

#include "kernel/syscall.h"

#include "user/user.h"



int main() {

struct procinfo info;

int pid = getpid();



if (getprocinfo(pid, &info) == 0) {

printf("PID: %d\nState: %d\nPriority: %d\nRuntime: %d\nWait: %d\nScheduled: %d\n",

info.pid, info.state, info.priority, info.rtime, info.wtime, info.nrun);

} else {

printf("Error: getprocinfo failed\n");

}

exit(0);

}*/