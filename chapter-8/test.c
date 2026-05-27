/*test drive with fread,fseek,ftell*/
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

#define BUF 10
#define NUMELE(arr) (sizeof(arr)/sizeof(arr[0]))

int main(int argc, char **argv)
{
  char buffer[BUF];
  size_t i = 0, ret;
  ssize_t loc;

  if (argc == 1)
    {
      perror("can't read file");
      exit(EXIT_FAILURE);
    }

  FILE *fp = fopen(argv[1], "r");

  while (i < BUF)
    {
      i++;
      fseek(fp, i, SEEK_SET);
      //  rewind(fp);
      loc = ftell(fp);
      ret = fread(buffer, sizeof(*buffer), NUMELE(buffer), fp);

      printf("position: %zu \n", loc);
      printf ( "token: %c\n", buffer[i]);
      printf("%zu. stream: %hhd\n", i, buffer[i]);
      printf("value: %zu\n", ret);

    }

  /* for (i = 0; i < BUF; i++) */
  /*   { */

  /*     printf("%zu. position: %zu\n", i,loc); */
  /*     printf("%zu. stream: %hhd\n", i,buffer[i]); */
  /*     printf("%zu. stream: %hhd\n", i, buffer[1]); */
  /*     printf("%zu. stream: %hhd\n", i, buffer[2]); */
  /*     printf("%zu. stream: %hhd\n", i,buffer[3]); */
  /*     printf("return value: %zu\n", ret); */

  /*   } */

  exit(EXIT_SUCCESS);
}
