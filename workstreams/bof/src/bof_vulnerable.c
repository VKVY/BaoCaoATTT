#include <stdio.h>
#include <string.h>

#define FEEDBACK_BUF_SIZE 32

/*
 * Lab-only simulation inspired by CVE-2019-18634.
 * It models password feedback by appending one '*' per input byte.
 */
int main(int argc, char **argv) {
    char feedback[FEEDBACK_BUF_SIZE];
    const char *input;
    size_t i;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <password-like-input>\n", argv[0]);
        return 1;
    }

    input = argv[1];
    memset(feedback, 0, sizeof(feedback));

    /* RISK: no bound check against sizeof(feedback); input longer than 31 bytes overflows feedback. */
    for (i = 0; i < strlen(input); i++) {
        feedback[i] = '*';
    }
    /* RISK: if i >= FEEDBACK_BUF_SIZE, this null terminator write is also out-of-bounds. */
    feedback[i] = '\0';

    printf("Feedback preview: %s\n", feedback);
    printf("Input length: %zu\n", strlen(input));
    return 0;
}
