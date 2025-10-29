
#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

static int spawn_and_get_hits(const char *child_path, const char *n_str, int *hits_out) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    }

    if (pid == 0) {
      
        execl(child_path, child_path, n_str, (char*)NULL);

        perror("execl");
        _exit(127);
    }

 
    int status = 0;
    if (waitpid(pid, &status, 0) < 0) {
        perror("waitpid");
        return -1;
    }

    if (WIFEXITED(status)) {
        int code = WEXITSTATUS(status); 
        *hits_out = code;
        return 0;
    } else if (WIFSIGNALED(status)) {
        fprintf(stderr, "Child terminated by signal %d\n", WTERMSIG(status));
        return -1;
    } else {
        fprintf(stderr, "Child exited abnormally\n");
        return -1;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <child_path> <N_throws>\n", argv[0]);
        fprintf(stderr, "Example: %s ./child 200\n", argv[0]);
        return 1;
    }

    const char *child_path = argv[1];
    const char *n_str = argv[2];

    char *end = NULL;
    long N = strtol(n_str, &end, 10);
    if (*end != '\0' || N <= 0) {
        fprintf(stderr, "Invalid N: %s\n", n_str);
        return 2;
    }

    int hits = 0;
    if (spawn_and_get_hits(child_path, n_str, &hits) != 0) {
        return 3;
    }

  
    double pi_est = 4.0 * (double)hits / (double)N;

    printf("Monte Carlo (single child)\n");
    printf("N (throws)      = %ld\n", N);
    printf("hits (8-bit)    = %d\n", hits);
    printf("pi_est          = %.6f\n", pi_est);

    if (N > 255) {
        fprintf(stderr,
                "Warning: child returned only 8-bit hits (=%d). "
                "For N > 255, result is truncated as per assignment.\n", hits);
    }
    return 0;
}
