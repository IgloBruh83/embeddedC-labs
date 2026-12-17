#include <stdio.h>

int main(void)
{
    size_t count = 0;
    int ch;

    printf("Enter an ASCII line: ");
    fflush(stdout);

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (ch > 127) {
            fprintf(stderr, "Only ASCII characters are supported.\n");
            return 1;
        }
        if (ch < '0' || ch > '9') {
            ++count;
        }
    }

    printf("Non-digit characters: %zu\n", count);
    return 0;
}
