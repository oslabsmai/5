#include "contracts.h"

int PrimeCount(int A, int B) {
  if (A < 2)
    A = 2;
  int count = 0;
  for (int n = A; n <= B && n > 0; n++) {
    int prime = 1;
    for (int d = 2; d < n; d++) {
      if (n % d == 0) {
        prime = 0;
        break;
      }
    }
    count += prime;
  }
  return count;
}

float Square(float A, float B) { return A * B; }
