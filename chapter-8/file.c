#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFSIZE 1024

int main(int argc, char **argv)
{
  int fd, n;
  char buf[BUFSIZE];

  if (argc == 1)
    exit(1);

  fd = open(argv[1], O_RDONLY, 0);
  n = read(fd, buf, sizeof(buf));
  printf("Bytes: %d\n", n);
  printf("%s", buf);

  return 0;
}
