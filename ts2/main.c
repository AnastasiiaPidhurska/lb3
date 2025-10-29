#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>

#define DEFAULT_BUFFER 127


void print_help() {
    printf("Simple Command Processor\n");
    printf("Usage: ./mini_shell [options]\n\n");
    printf("Options:\n");
    printf("  -h, --help            Show this help message\n");
    printf("  -b, --buffer <size>   Set input buffer size (default 127)\n\n");
    printf("Description:\n");
    printf("This program acts as a simplified shell that executes user commands.\n");
    printf("Type any command as in terminal.\n");
    printf("To exit, type 'stop'.\n");
}


void exit_routine() {
    printf("Wait 3 seconds...\n");
    sleep(3);
    system("clear");
}

int main(int argc, char *argv[]) {
    int buffer_size = DEFAULT_BUFFER;
    int opt;

    
    struct option long_opts[] = {
        {"help", no_argument, 0, 'h'},
        {"buffer", required_argument, 0, 'b'},
        {0, 0, 0, 0}
    };

  
    while ((opt = getopt_long(argc, argv, "hb:", long_opts, NULL)) != -1) {
        switch (opt) {
            case 'h':
                print_help();
                return 0;
            case 'b':
                buffer_size = atoi(optarg);
                if (buffer_size <= 0) {
                    fprintf(stderr, "Invalid buffer size. Must be > 0.\n");
                    return 1;
                }
                break;
            default:
                fprintf(stderr, "Unknown option. Use -h for help.\n");
                return 1;
        }
    }

    
    char *user = getenv("USER");
    if (!user) user = "user";

    printf("Welcome, %s!\n", user);
    atexit(exit_routine);  

  
    char *command = malloc(buffer_size);
    if (!command) {
        perror("malloc");
        return 1;
    }

   
    while (1) {
        printf("[%s]$ ", user);
        fflush(stdout);

        if (!fgets(command, buffer_size, stdin)) {
            printf("\nEnd of input detected. Exiting...\n");
            break;
        }

        command[strcspn(command, "\n")] = '\0';

        if (strcmp(command, "stop") == 0) {
            printf("Stopping the shell...\n");
            break;
        }

        if (strlen(command) == 0) continue;

        
        int result = system(command);
        if (result == -1) {
            perror("system");
        } else if (result != 0) {
            printf("Command failed: %s\n", command);
        }
    }

    free(command);
    return 0;
}
