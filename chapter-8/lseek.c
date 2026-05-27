#include <stddef.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

#define BUFSIZE 1024

int get(size_t fd,long pos, char *buf,size_t n)
{
  if (lseek(fd, pos, 0) >= 0)
    return read(fd, buf, n);
  else
    return -1;
}

int main(int argc, char **argv)
{
  size_t fd, n,result;
  char buf[BUFSIZE];
  fd = open(argv[1], O_RDONLY, 0666);
  n = read(fd, buf, sizeof(buf));
  result = get(fd,  argc - 2, buf, n); //set argc to 0
  printf("%ld", result);
  close(fd);
  return 0;
}
