#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h" 
// user.h already has struct procinfo!

int
main(int argc, char *argv[])
{
  if(argc < 2){
    printf("Usage: boost <pid>\n");
    exit(1);
  }

  int pid = atoi(argv[1]);
  
  // 1. Call the Boost Syscall
  if(boostproc(pid) < 0){
      printf("Error: Process %d not found.\n", pid);
      exit(1);
  }

  printf("Process %d boosted to Priority 0.\n", pid);

  // 2. IMMEDIATE VERIFICATION
  // We check the priority instantly, before the process has a chance to run.
  struct procinfo info;
  if (getprocinfo(pid, &info) == 0) {
      printf("VERIFICATION: PID %d is now at Priority %d\n", info.pid, info.priority);
  } else {
      printf("Error: Could not retrieve info for PID %d\n", pid);
  }

  exit(0);
}