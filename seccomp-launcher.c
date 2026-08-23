
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <seccomp.h>

int main(int argc, char *argv[]) {
    scmp_filter_ctx ctx;

    ctx = seccomp_init(SCMP_ACT_KILL);
    if (ctx == NULL) {
        fprintf(stderr, "Failed to initialize seccomp\n");
        return 1;
    }

    int allowed_syscalls[] = {
        SCMP_SYS(read), SCMP_SYS(write), SCMP_SYS(open), SCMP_SYS(openat),
        SCMP_SYS(close), SCMP_SYS(fstat), SCMP_SYS(newfstatat), SCMP_SYS(stat),
        SCMP_SYS(lstat), SCMP_SYS(statx), SCMP_SYS(statfs), SCMP_SYS(access),
        SCMP_SYS(faccessat), SCMP_SYS(faccessat2), SCMP_SYS(mmap), SCMP_SYS(munmap),
        SCMP_SYS(mprotect), SCMP_SYS(brk), SCMP_SYS(madvise), SCMP_SYS(execve),
        SCMP_SYS(exit), SCMP_SYS(exit_group), SCMP_SYS(rt_sigaction),
        SCMP_SYS(rt_sigprocmask), SCMP_SYS(rt_sigreturn), SCMP_SYS(sigaltstack),
        SCMP_SYS(arch_prctl), SCMP_SYS(prctl), SCMP_SYS(set_tid_address),
        SCMP_SYS(set_robust_list), SCMP_SYS(rseq), SCMP_SYS(prlimit64),
        SCMP_SYS(ioctl), SCMP_SYS(getrandom), SCMP_SYS(wait4), SCMP_SYS(waitid),
        SCMP_SYS(clone), SCMP_SYS(fork), SCMP_SYS(vfork), SCMP_SYS(dup),
        SCMP_SYS(dup2), SCMP_SYS(fcntl), SCMP_SYS(pipe), SCMP_SYS(pipe2),
        SCMP_SYS(readlink), SCMP_SYS(getcwd), SCMP_SYS(chdir), SCMP_SYS(lseek),
        SCMP_SYS(pread64), SCMP_SYS(readv), SCMP_SYS(writev), SCMP_SYS(splice),
        SCMP_SYS(poll), SCMP_SYS(ppoll), SCMP_SYS(select), SCMP_SYS(pselect6),
        SCMP_SYS(futex), SCMP_SYS(getdents64), SCMP_SYS(sched_getaffinity),
        SCMP_SYS(getresuid), SCMP_SYS(getresgid), SCMP_SYS(geteuid),
        SCMP_SYS(getuid), SCMP_SYS(getegid), SCMP_SYS(getgid), SCMP_SYS(getpid),
        SCMP_SYS(gettid), SCMP_SYS(getppid), SCMP_SYS(getpgrp), SCMP_SYS(setpgid),
        SCMP_SYS(setfsuid), SCMP_SYS(setfsgid), SCMP_SYS(uname), SCMP_SYS(sysinfo),
        SCMP_SYS(clock_gettime), SCMP_SYS(gettimeofday), SCMP_SYS(kill),
        SCMP_SYS(tgkill), SCMP_SYS(listxattr), SCMP_SYS(socket), SCMP_SYS(connect),
        SCMP_SYS(getsockopt), SCMP_SYS(setsockopt), SCMP_SYS(sendto),
        SCMP_SYS(recvfrom), SCMP_SYS(restart_syscall)
    };

    int num_syscalls = sizeof(allowed_syscalls) / sizeof(allowed_syscalls[0]);

    for (int i = 0; i < num_syscalls; i++) {
        if (seccomp_rule_add(ctx, SCMP_ACT_ALLOW, allowed_syscalls[i], 0) < 0) {
            fprintf(stderr, "Failed to add rule for syscall index %d\n", i);
            seccomp_release(ctx);
            return 1;
        }
    }

    if (seccomp_load(ctx) < 0) {
        fprintf(stderr, "Failed to load seccomp filter\n");
        seccomp_release(ctx);
        return 1;
    }

    printf("Seccomp filter active (%d syscalls allowed). Launching restricted shell...\n", num_syscalls);
    execvp("/bin/bash", argv);

    perror("execvp failed");
    return 1;
}
