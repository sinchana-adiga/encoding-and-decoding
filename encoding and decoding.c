//encoding
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAXMSG 1024

const char *forbidden[] = {
    "attack", "bomb", "kill", "terror", "assault", "explode", "kargil", "midnight", NULL
};

void to_lower_copy(const char *src, char *dst, size_t n) {
    size_t i;
    for (i = 0; i < n-1 && src[i]; ++i) dst[i] = (char)tolower((unsigned char)src[i]);
    dst[i] = '\0';
}

int contains_forbidden(const char *msg) {
    char lower[MAXMSG];
    to_lower_copy(msg, lower, sizeof(lower));
    for (int i = 0; forbidden[i] != NULL; ++i) {
        if (strstr(lower, forbidden[i]) != NULL) return 1;
    }
    return 0;
}

int main(void) {
    char msg[MAXMSG];

    printf("Enter plaintext (letters and spaces only):\n");
    if (!fgets(msg, sizeof(msg), stdin)) return 1;
    msg[strcspn(msg, "\n")] = '\0'; // trim newline

    if (contains_forbidden(msg)) {
        printf("Refusing to encode: message contains forbidden content.\n");
        return 0;
    }

    // Encode
    int first = 1;
    for (size_t i = 0; msg[i] != '\0'; ++i) {
        unsigned char c = (unsigned char)msg[i];
        int code = -1;
        if (c == ' ') code = 0; // 00
        else if (c >= 'A' && c <= 'Z') code = (c - 'A') + 1; // 1..26
        else if (c >= 'a' && c <= 'z') code = (c - 'a') + 27; // 27..52
        else {
            fprintf(stderr, "Error: unsupported character '%c' at position %zu\n", c, i);
            return 1;
        }

        if (!first) putchar(' ');
        printf("%02d", code); // two-digit zero-padded
        first = 0;
    }
    putchar('\n');
    return 0;
}

//decoding


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXLINE 4096

int main(void) {
    char line[MAXLINE];

    printf("Enter coded numeric sequence (tokens separated by spaces, e.g. 01 02 27 00 ...):\n");
    if (!fgets(line, sizeof(line), stdin)) return 1;
    line[strcspn(line, "\n")] = '\0';

    char *p = line;
    char *token;
    int first = 1;
    token = strtok(p, " \t");
    while (token) {
        // parse integer
        char *endptr;
        long v = strtol(token, &endptr, 10);
        if (*endptr != '\0') {
            fprintf(stderr, "Invalid token: '%s'\n", token);
            return 1;
        }
        if (v < 0 || v > 99) {
            fprintf(stderr, "Token out of range: %ld\n", v);
            return 1;
        }

        char out = '?';
        if (v == 0) out = ' ';
        else if (v >= 1 && v <= 26) out = (char)('A' + (v - 1));
        else if (v >= 27 && v <= 52) out = (char)('a' + (v - 27));
        else {
            fprintf(stderr, "Unsupported code: %02ld\n", v);
            return 1;
        }

        if (!first) putchar('\0'); // no-op to keep logic simple
        putchar(out);
        first = 0;
        token = strtok(NULL, " \t");
    }
    putchar('\n');
    return 0;
}

