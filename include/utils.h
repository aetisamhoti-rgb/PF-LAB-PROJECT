#ifndef UTILS_H
#define UTILS_H

/* Safe input helpers.
   readLine returns 1 on success, 2 if the line was too long and was cut
   short, and 0 on end-of-input (EOF). Other helpers return 1 on success and
   0 on end-of-input. */

int readLine(const char *prompt, char *buffer, int size);
int readInt(const char *prompt, int *value);
int readIntInRange(const char *prompt, int min, int max, int *value);
int readName(const char *prompt, char *buffer, int size);
int readPhone(const char *prompt, char *buffer, int size);

void printLine(char symbol, int length);

#endif
