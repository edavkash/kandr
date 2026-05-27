#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFSIZE 1024

int get(long pos, char *buf, FILE *fp)
{
  if (fseek(fp, pos, SEEK_SET) >= 0)
    return fread(buf,sizeof(char), BUFSIZE, fp);
  else
    return -1;
}

int main(int argc, char **argv)
{
  FILE *fp;
  size_t i,n,result;
  char buf[BUFSIZE];

  fp = fopen(argv[1], "r");

  result = get( 0, buf, fp);
  printf("%zu\n", result);

  while ((n = fread(buf, 1, sizeof(buf), fp)) > 0)
    {
      size_t log = fwrite(buf, 1, n, fp);
      printf("contents: %zu\n",log);
    }

  printf("Checking Log\n");
  /* for (i = 0; i < n; i++) */
  /*   { */
  /*     printf("%hhd\n",buf[i]); */
  /*   } */

  fclose(fp);
  return 0;
}
