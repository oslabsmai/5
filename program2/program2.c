#define _POSIX_C_SOURCE 200809L
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef __APPLE__
#define LIB_EXT ".dylib"
#else
#define LIB_EXT ".so"
#endif

static const char *libs[2] = {"./libimpl1" LIB_EXT, "./libimpl2" LIB_EXT};
static const char *names[2] = {"naive primes, rectangle",
                               "sieve of Eratosthenes, right triangle"};

typedef struct {
  void *handle;
  int (*prime_count)(int, int);
  float (*square)(float, float);
} library;

int load(library *lib, const char *path) {
  void *handle = dlopen(path, RTLD_LAZY);
  if (handle == NULL) {
    fprintf(stderr, "dlopen: %s\n", dlerror());
    return -1;
  }
  library tmp = {handle, NULL, NULL};
  *(void **)(&tmp.prime_count) = dlsym(handle, "PrimeCount");
  *(void **)(&tmp.square) = dlsym(handle, "Square");
  if (tmp.prime_count == NULL || tmp.square == NULL) {
    fprintf(stderr, "dlsym: %s\n", dlerror());
    dlclose(handle);
    return -1;
  }
  if (lib->handle != NULL && dlclose(lib->handle) != 0)
    fprintf(stderr, "dlclose: %s\n", dlerror());
  *lib = tmp;
  return 0;
}

int main(void) {
  library lib = {NULL, NULL, NULL};
  int current = 0;
  if (load(&lib, libs[current]) < 0)
    return 1;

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
      int next = 1 - current;
      if (load(&lib, libs[next]) == 0) {
        current = next;
        printf("switched to implementation %d (%s)\n", current + 1,
               names[current]);
      }
    } else if (cmd == 1) {
      if (sscanf(line, "%*d %d %d %n", &a, &b, &extra) != 2 || line[extra] ||
          a < 1 || b < 1) {
        fputs("usage: 1 A B (natural A, B)\n", stderr);
        continue;
      }
      int count = lib.prime_count(a, b);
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
      printf("Square(%g, %g) = %g\n", x, y, lib.square(x, y));
    } else {
      fputs("unknown command\n", stderr);
    }
  }
  free(line);
  int result = 0;
  if (dlclose(lib.handle) != 0) {
    fprintf(stderr, "dlclose: %s\n", dlerror());
    result = 1;
  }
  return result;
}
