#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define BUFSIZE 1024

int get(long pos, char *buf, FILE *fp)
{
  if (fseek(fp, pos, SEEK_SET) == 0)
    return fread(buf, 1, BUFSIZE, fp);
  return -1;
}

int main(int argc, char **argv)
{
  FILE *fp;
  size_t n, result;
  char buf[BUFSIZE];

  fp = fopen(argv[1], "r");

  n = fread(buf, 1, sizeof(buf), fp);

  result = get(0, buf, fp);
  printf("%zu\n", result);

  fclose(fp);
  exit(EXIT_SUCCESS);
}
