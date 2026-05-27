#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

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

  /*The fseek function and rewind perform the same thing rewind has no return
  value but fseek returns 0, Upon successful completion
  --------------------------------------------------------
  (void)fseek(fp,0L,SEEK_END);
  --------------------------------------------------------
  */

  size = ftell(fp);
  rewind(fp);
  printf("size of file: %zu", size);
  fclose(fp);
  exit(0);
}
