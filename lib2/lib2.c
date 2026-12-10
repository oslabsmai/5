#include <stdlib.h>

#include "contracts.h"

int PrimeCount(int A, int B) {
  if (A < 2)
    A = 2;
  if (B < A)
    return 0;
  size_t size = (size_t)B + 1;
  char *composite = calloc(size, 1);
  if (composite == NULL)
    return -1;
  for (size_t i = 2; i * i < size; i++)
    if (!composite[i])
      for (size_t j = i * i; j < size; j += i)
        composite[j] = 1;
  int count = 0;
  for (size_t n = (size_t)A; n < size; n++)
    count += !composite[n];
  free(composite);
  return count;
}

float Square(float A, float B) { return A * B / 2; }
