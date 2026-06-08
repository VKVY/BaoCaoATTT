#include <stdio.h>

/*
 * Lab-only simulation inspired by CVE-2004-2026.
 * The bug is using attacker-controlled text as the printf format string.
 */
int main(int argc, char **argv) {
    const char *user_input;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log-message>\n", argv[0]);
        return 1;
    }

    /* Source: attacker-controlled input from the command line. */
    user_input = argv[1];
    printf("Log entry: ");

    /*
     * FORMAT STRING RISK:
     * `user_input` is passed directly as the format string.
     * An attacker can inject specifiers like %x, %s, or %n to read or write memory.
     */
    printf(user_input);
    printf("\n");
    return 0;
}
