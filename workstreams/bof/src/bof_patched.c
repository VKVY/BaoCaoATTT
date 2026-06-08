#include <stdio.h>
#include <string.h>

#define FEEDBACK_BUF_SIZE 32

/*
 * Patched lab version: all writes are bounded by the destination size.
 */
int main(int argc, char **argv) {
    char feedback[FEEDBACK_BUF_SIZE];
    const char *input;
    size_t i;
    size_t max_feedback = FEEDBACK_BUF_SIZE - 1;
    size_t input_len;
    size_t feedback_len;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <password-like-input>\n", argv[0]);
        return 1;
    }

    input = argv[1];
    input_len = strlen(input);
    feedback_len = input_len < max_feedback ? input_len : max_feedback;

    memset(feedback, 0, sizeof(feedback));
    for (i = 0; i < feedback_len; i++) {
        feedback[i] = '*';
    }
    feedback[feedback_len] = '\0';

    if (input_len > max_feedback) {
        printf("Input too long for full feedback; output was safely truncated.\n");
    }
    printf("Feedback preview: %s\n", feedback);
    printf("Input length: %zu\n", input_len);
    return 0;
}
