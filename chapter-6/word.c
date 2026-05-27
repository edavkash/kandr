#include <ctype.h>
#include <stdio.h>
#include "common.h"

int getword(char *word, int lim)
{
  int c;
  char *nword = word;

  while (isspace(c = getch()))
    ;

  if (c != EOF)
    *nword++ = c;

  if (!isalpha(c))
    {
      *nword = '\0';
      return c;
    }

  for (; --lim > 0; nword++)
    if (!isalnum(*nword = getch()))
      {
        ungetch(*nword);
        break;
      }


  *nword = '\0';
  return word[0];
}


#ifdef _START_
int main()
{
  char word[BUFSIZE];
  while (getword(word, sizeof(word)) > 0)
    printf("%s\n",word);

  return 0;
}
#endif
