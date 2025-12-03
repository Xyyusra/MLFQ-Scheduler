#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h" 

// --- MANUAL SLEEP FUNCTION ---
// If system sleep is broken, we use this.
// It uses uptime() which is standard in all xv6.
void mysleep(int ticks) {
    int start = uptime();
    while((uptime() - start) < ticks) {
        // yield(); // Use yield if available, otherwise just spin
    }
}
// -----------------------------

int
main(int argc, char *argv[])
{
  int pid;

  printf("MLFQ Test: Creating a CPU-bound child...\n");

  pid = fork();

  if (pid < 0) {
    printf("Fork failed\n");
    exit(1);
  }

  if (pid == 0) {
    // --- CHILD PROCESS (The Spinner) ---
    double x = 0;
    for(;;) {
        x += 1.0; 
        x = x * 1.5;
    }
  } else {
    // --- PARENT PROCESS (The Monitor) ---
    struct procinfo info;
    int last_prio = -1;
    
    //printf("Monitoring PID %d. Expect Sawtooth: 3 -> 2 -> 1 -> 0 ... -> 3\n", pid);

    for (int i = 0; i < 200; i++) {
        if (getprocinfo(pid, &info) == 0) {
            if (info.priority != last_prio || i % 10 == 0) {
                printf("t=%d | PID: %d | Prio: %d | Rtime: %d\n", 
                       i, info.pid, info.priority, info.rtime);
                last_prio = info.priority;
            }
        }
        
        // Use our manual sleep instead of system sleep
        mysleep(5); 
    }

    printf("Test finished. Killing child.\n");
    kill(pid);
    wait(0);
  }
  
  exit(0);
}