#include <stdio.h>
#include "common.h"

int main()
{
  int i;

  for (i = 0; i < NKEYS; i++)
    {
      if (keytab[i].keycount > 0)
        printf("%4d %s\n",keytab[i].keycount, keytab[i].keyword);
    }

  return 0;
}
