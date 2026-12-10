#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>

#include "contracts.h"

int main(void) {
  char *line = NULL;
  size_t capacity = 0;
  int cmd, a, b, extra;
  float x, y;

  while (getline(&line, &capacity, stdin) >= 0) {
    if (sscanf(line, "%d", &cmd) != 1) {
      fputs("unknown command\n", stderr);
      continue;
    }
    if (cmd == 0) {
      puts("switching is not supported in program 1");
    } else if (cmd == 1) {
      if (sscanf(line, "%*d %d %d %n", &a, &b, &extra) != 2 || line[extra] ||
          a < 1 || b < 1) {
        fputs("usage: 1 A B (natural A, B)\n", stderr);
        continue;
      }
      int count = PrimeCount(a, b);
      if (count < 0)
        fputs("PrimeCount failed\n", stderr);
      else
        printf("PrimeCount(%d, %d) = %d\n", a, b, count);
    } else if (cmd == 2) {
      if (sscanf(line, "%*d %f %f %n", &x, &y, &extra) != 2 || line[extra] ||
          x < 0 || y < 0) {
        fputs("usage: 2 A B (non-negative A, B)\n", stderr);
        continue;
      }
      printf("Square(%g, %g) = %g\n", x, y, Square(x, y));
    } else {
      fputs("unknown command\n", stderr);
    }
  }
  free(line);
  return 0;
}
