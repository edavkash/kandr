#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define BUF 10
#define NUMELE(arr) (sizeof(arr) / sizeof((arr)[0]))
#define LASTELE(arr) (NUMELE(arr) - 1)

int main()
{

  ssize_t n, n_array;
  ssize_t *p, size_of_array[BUF];
  ssize_t last, last_array;

  n_array = NUMELE(size_of_array);
  printf("total element:%zu\n", n_array);

  last_array = NUMELE(size_of_array);
  printf("last element:%zu\n", last_array);

  for (n = 0; n < n_array; n++)
    {
      size_of_array[n] = n;
      printf("element: %zu\n",size_of_array[n]);
    }


  exit(EXIT_SUCCESS);
}
