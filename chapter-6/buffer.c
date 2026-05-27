#include <stdio.h>
#include "common.h"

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

void ungets(char *s)
{
  int len;
  len = strlen(s);
  while (len > 0)
    ungetch(s[--len]);
}
