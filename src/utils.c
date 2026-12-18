#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>
#include "utils.h"
#include "config.h"

#define NAME_BUF_SAFE 128

/* Read one line with fgets, strip '\n'. If the line does not fit, the rest
   is discarded and the function returns 2 so the caller can reject it. */
int readLine(const char *prompt, char *buffer, int size)
{
    size_t len;
    int c;
    int truncated = 0;

    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }
    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        truncated = 1;
        while ((c = getchar()) != '\n' && c != EOF) {
            /* discard rest of an over-long line */
        }
    }
    return truncated ? 2 : 1;
}

/* Keep asking until a whole number is entered. */
int readInt(const char *prompt, int *value)
{
    char buffer[32];
    char *end;
    long number;
    int status;

    while (1) {
        status = readLine(prompt, buffer, (int)sizeof(buffer));
        if (status == 0) {
            return 0;
        }
        if (status == 2) {
            printf("Input is too long.\n");
            continue;
        }
        if (buffer[0] == '\0') {
            printf("Input cannot be empty.\n");
            continue;
        }
        number = strtol(buffer, &end, 10);
        if (*end != '\0') {
            printf("Please enter a whole number.\n");
            continue;
        }
        if (number < INT_MIN || number > INT_MAX) {
            printf("Number is too large.\n");
            continue;
        }
        *value = (int)number;
        return 1;
    }
}

int readIntInRange(const char *prompt, int min, int max, int *value)
{
    int number;

    while (1) {
        if (!readInt(prompt, &number)) {
            return 0;
        }
        if (number < min || number > max) {
            printf("Enter a number between %d and %d.\n", min, max);
            continue;
        }
        *value = number;
        return 1;
    }
}

/* Non-empty name, no '|' (file delimiter), surrounding spaces trimmed. */
int readName(const char *prompt, char *buffer, int size)
{
    char temp[NAME_BUF_SAFE];
    char *start;
    size_t len;
    int status;

    while (1) {
        status = readLine(prompt, temp, (int)sizeof(temp));
        if (status == 0) {
            return 0;
        }
        if (status == 2) {
            printf("Name is too long (max %d characters).\n", size - 1);
            continue;
        }
        start = temp;
        while (*start == ' ') {
            start++;
        }
        len = strlen(start);
        while (len > 0 && start[len - 1] == ' ') {
            start[--len] = '\0';
        }
        if (len == 0) {
            printf("Name cannot be empty.\n");
        } else if (strchr(start, '|') != NULL) {
            printf("Name cannot contain the '|' character.\n");
        } else if ((int)len >= size) {
            printf("Name is too long (max %d characters).\n", size - 1);
        } else {
            strcpy(buffer, start);
            return 1;
        }
    }
}

/* Digits only, 7 to 15 characters. */
int readPhone(const char *prompt, char *buffer, int size)
{
    char temp[NAME_BUF_SAFE];
    size_t i, len;
    int ok, status;

    while (1) {
        status = readLine(prompt, temp, (int)sizeof(temp));
        if (status == 0) {
            return 0;
        }
        if (status == 2) {
            printf("Phone must be 7-15 digits (numbers only).\n");
            continue;
        }
        len = strlen(temp);
        ok = (len >= 7 && len <= 15 && (int)len < size);
        for (i = 0; ok && i < len; i++) {
            if (!isdigit((unsigned char)temp[i])) {
                ok = 0;
            }
        }
        if (ok) {
            strcpy(buffer, temp);
            return 1;
        }
        printf("Phone must be 7-15 digits (numbers only).\n");
    }
}

void printLine(char symbol, int length)
{
    int i;

    for (i = 0; i < length; i++) {
        putchar(symbol);
    }
    putchar('\n');
}
