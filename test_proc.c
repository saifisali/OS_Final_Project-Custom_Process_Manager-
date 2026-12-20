#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <errno.h>

#define SYS_GET_PROC_INFO 462

struct proc_info {
    pid_t pid;
    pid_t ppid;
    long state;
    int prio;
    int nice_val;
    unsigned long nvcsw;
    unsigned long nivcsw;
    unsigned long vm_size;
    char comm[16];
};

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <PID>\n", argv[0]);
        return 1;
    }

    pid_t pid = (pid_t)atoi(argv[1]);
    struct proc_info info;

    long res = syscall(SYS_GET_PROC_INFO, pid, &info);
    if (res != 0) {
        perror("syscall failed");
        return 1;
    }

    printf("Process Name: %s\n", info.comm);
    printf("PID: %d | PPID: %d\n", info.pid, info.ppid);
    printf("State: %ld | Priority: %d | Nice: %d\n", info.state, info.prio, info.nice_val);
    printf("Voluntary Context Switches: %lu\n", info.nvcsw);
    printf("Involuntary Context Switches: %lu\n", info.nivcsw);
    printf("Virtual Memory Pages: %lu\n", info.vm_size);

    return 0;
}
