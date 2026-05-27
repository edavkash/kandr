#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char **argv)
{
  FILE *fp;
  size_t size;

  if (argc == 1)
    {
      fprintf(stderr,"%s: few arguments",argv[0]);
      exit(1);
    }

  fp = fopen(argv[1], "r");
  fseek(fp,0,SEEK_END);
  size = ftell(fp);
  printf("size of file: %zu", size);
  fclose(fp);
  exit(0);
}
