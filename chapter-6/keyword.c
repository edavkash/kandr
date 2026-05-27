#include <stddef.h>
#include <stdio.h>
#include "common.h"

struct key keytab[] =
{
  {"auto", 0},
  {"break", 0},
  {"case", 0},
  {"const", 0},
  {"continue", 0},
  {"default", 0},
  {"unsigned", 0},
  {"void",0},
  {"volatile", 0},
  {"while", 0},
};

#define NKEYS (sizeof(keytab) / sizeof(keytab[0]))

int main()
{
  char word[MAXWORD];
  struct key *ptr;

  while (getword(word, MAXWORD) != EOF)
    if (isalpha(word[0]))
      if ((ptr = binsearch(word, keytab, NKEYS)) != NULL)
        ptr->keycount++;

  for (ptr = keytab; ptr < keytab + NKEYS; ptr++)
    if (ptr->keycount > 0)
      printf("%4d %s\n",ptr->keycount, ptr->keyword);

  return 0;
}


struct key *binsearch(char *word, struct key tab[], int n)
{
  int cond;
  struct key *low = &tab[0];
  struct key *high = &tab[n-1];
  struct key * mid;

  while (low <= high)
    {
      mid = low + (high - low) / 2;
      if ((cond = strcmp(word, mid->keyword)) < 0)
        high = mid - 1;
      else if (cond > 0)
        low = mid + 1;
      else
        return mid;
    }
  return NULL;
}
