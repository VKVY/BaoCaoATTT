#include <stdio.h>

/*
 * Patched lab version: user input is printed as data, not as a format string.
 */
int main(int argc, char **argv) {
    const char *user_input;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log-message>\n", argv[0]);
        return 1;
    }

    user_input = argv[1];
    printf("Log entry: ");
    printf("%s", user_input);
    printf("\n");
    return 0;
}
