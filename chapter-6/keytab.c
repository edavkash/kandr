#include <stddef.h>
#include <stdio.h>
#include "common.h"

struct key keytab[] =
{
  {"int", 0},
  {"char", 0},
  {"void", 0},
  {"const", 0},
  {"auto", 0},
  {"break", 0},
  {"continue", 0},
  {"default", 0},
  {"case", 0},
  {"unsigned", 0},
  {"while", 0},
  {"volatile", 0},
};
#define NKEYS (sizeof(keytab) / sizeof(keytab[0]))

int main()
{
  size_t i;
  char word[MAXWORD];

  while (getword(word, MAXWORD) != EOF)
    if (isalpha(word[0]))
      if ((i = bin_search(word, keytab, NKEYS ))>= 0)
        keytab[i].keycount++;

  for (i = 0; i < NKEYS; i++)
    if (keytab[i].keycount > 0)
      printf("%4d %s\n",keytab[i].keycount, keytab[i].keyword);

  return 0;
}


int bin_search(char *word, struct key tab[], int n)
{
  int cond;
  int low, mid, high;

  low = 0;
  high = n - 1;

  while (low <= high)
    {
      mid = (low + high) / 2;
      if ((cond = strcmp(word, tab[mid].keyword)) < 0)
        high = mid - 1;
      else if (cond > 0)
        low = mid + 1;
      else
        return mid;
    }

  return -1;
}
