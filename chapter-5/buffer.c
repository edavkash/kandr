#include <stdio.h>
#include "globals.h"

char buf[BUFSIZE];
int bufp = 0;

int getch()
{
  return (bufp > 0) ? buf[--bufp] : getchar();
}

void ungetch(int c)
{
  if (bufp >= BUFSIZE)
    printf("ungetch: stack overflow");
  else
    buf[bufp++] = c;
}
