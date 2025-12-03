#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h" 

// NOTE: We do NOT define struct procinfo here because it is in user.h

// Manual declaration of sleep to avoid implicit declaration errors
int sleep(int);

void cpu_bound_task() {
    double x = 0;
    for(;;) {
        x += 1.0;
        x = x * 1.5;
    }
}

void io_bound_task() {
    for(;;) {
        // Sleep yields the CPU immediately
        sleep(1); 
    }
}

void print_process_status(int pid, char* label) {
    struct procinfo info; // Uses definition from user.h
    
    if (getprocinfo(pid, &info) == 0) {
        printf("  %s (PID %d): Prio %d | Rtime %d\n", label, pid, info.priority, info.rtime);
    }
}

int main(int argc, char *argv[]) {
    printf("=== MLFQ Fairness Test ===\n");
    printf("Goal: I/O (Interactive) stays at Prio 0. CPU (Hog) drops to Prio 3.\n\n");

    // 1. Start CPU Bound Process
    int pid_cpu = fork();
    if (pid_cpu == 0) {
        cpu_bound_task();
        exit(0);
    }

    // 2. Start I/O Bound Process
    int pid_io = fork();
    if (pid_io == 0) {
        io_bound_task();
        exit(0);
    }

    // 3. Monitor Loop (Run for ~10 seconds)
    for (int i = 1; i <= 10; i++) {
        sleep(10); // Wait 1 second (10 ticks)
        
        printf("--- Time: %d seconds ---\n", i);
        print_process_status(pid_cpu, "CPU Hog ");
        print_process_status(pid_io,  "I/O User");
    }

    // 4. Cleanup
    printf("\nTest finished. Killing children...\n");
    kill(pid_cpu);
    kill(pid_io);
    wait(0);
    wait(0);
    
    exit(0);
}