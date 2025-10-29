#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <math.h>

static double frand_11(unsigned int *seed) {
   
    int r = rand_r(seed);                
    double u = (double)r / RAND_MAX;    
    return 2.0 * u - 1.0;               
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <N_throws>\n", argv[0]);
        return 1;
    }

    char *end = NULL;
    long N = strtol(argv[1], &end, 10);
    if (*end != '\0' || N <= 0) {
        fprintf(stderr, "Invalid N: %s\n", argv[1]);
        return 2;
    }

   
    unsigned int seed = (unsigned int)(time(NULL) ^ getpid());

    long hits = 0;
    for (long i = 0; i < N; ++i) {
        double x = frand_11(&seed);
        double y = frand_11(&seed);
        if (x*x + y*y <= 1.0) {
            ++hits;
        }
    }

   
    int exit_code = (int)(hits & 0xFF);
    return exit_code;
}
