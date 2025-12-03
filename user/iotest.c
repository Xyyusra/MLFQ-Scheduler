#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// --- THE CRITICAL FIX ---
// We tell the compiler: "Trust me, there is a function called sleep 
// that takes an int and returns an int."
int sleep(int);
// ------------------------

int
main(int argc, char *argv[])
{
  int pid = getpid();
  printf("I/O Test started (PID %d). Should stay at Priority 0.\n", pid);

  // Run for about 100 iterations
  for (int i = 0; i < 100; i++) {
      
      // 1. Do a tiny bit of CPU work (not enough to trigger a tick)
      for (int k = 0; k < 100000; k++) {
          asm("nop"); 
      }

      // 2. REAL I/O Simulation
      // This calls the kernel syscall. The process stops running 
      // and gives up the CPU. The scheduler sees this as "Good Behavior".
      sleep(1); 
  }
  
  printf("I/O Test finished.\n");
  exit(0);
}
