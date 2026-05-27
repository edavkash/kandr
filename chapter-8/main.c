#include <stdio.h>
#include <stdlib.h>

char* read_file(const char* path)
{
  FILE* f = fopen(path, "rb");

  fseek(f, 0, SEEK_END);
  ssize_t size = ftell(f);
  rewind(f);

  char* buffer = malloc(size + 1);
  fread(buffer, 1, size, f);
  buffer[size] = 0;

  fclose(f);
  return buffer;
}

int main(int argc, char **argv)
{
  char *file = read_file(argv[1]);
  fprintf(stderr, "content:%s\n", file);
  exit(EXIT_SUCCESS);
}
