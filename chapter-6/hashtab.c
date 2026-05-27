#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"

static struct nlist *hashtab[HASHSIZE];

// hash function

unsigned hash(char *s)
{
  unsigned hashval;
  for (hashval = 0; *s != '\0'; s++)
    hashval = *s + 31 *hashval;
  return hashval % HASHSIZE;
}

// lookup table: look for s in hastab

struct nlist *lookup(char *s)
{
  struct nlist *np;
  for (np = hashtab[hash(s)]; np != NULL; np = np->next)
    if (strcmp(s, np->name) == 0)
      return np; // found
  return NULL; //Not found
}

// install: put (name,defn) in hastab
struct nlist *install(char *name, char *defn)
{
  struct nlist *np;
  unsigned hashval;

  if ((np = lookup(name)) == NULL) //name not found
    {
      np = (struct nlist *)malloc(sizeof(*np));
      if (np == NULL || (np->name = strdup(name)) == NULL)
        return NULL;
      hashval = hash(name);
      np->next = hashtab[hashval];
      hashtab[hashval] = np;
    }
  else
    free((void *)np->defn);
  if ((np->defn = strdup(defn)) == NULL)
    return NULL;
  return np;
}


// TODO: main() is still a work in progress

int main()
{
  char word[BUFSIZE];
  struct nlist *ptr;
  while (getword(word, sizeof(word)) != EOF)
    if (strcmp(word, "#") == 0)
      getdef();
    else if (!isalpha(word[0]))
      printf("%s", word);
    else if ((ptr = lookup(word)) == NULL)
      printf("%s", word);
    else
      ungets(ptr->defn);
  return 0;
}

void getdef(void)
{
  int i;
  char def[BUFSIZE], dir[BUFSIZE], name[BUFSIZE];
  skipblanks();

  if (!isalpha(getword(dir, BUFSIZE)))
    buf_error(dir[0], "unknown item(s), expected a directive after #");
  else if (strcmp(dir, "define") == 0)
    {
      skipblanks();
      if (!isalpha(getword(name, BUFSIZE)))
        buf_error(name[0], "non-alpha name expected in define");
      else
        {
          skipblanks();
          for (i = 0; i < BUFSIZE; i++)
            if ((def[i] = getch()) == EOF || def[i] == '\n')
              break;

          def[i] = '\0';

          if (i <= 0)
            buf_error('\n', "incomplete define");
          else
            install(name,def);
        }
    }
  else if (strcmp(dir, "undef") == 0)
    {
      skipblanks();
      if (!isalpha(getword(name, BUFSIZE)))
        buf_error(name[0], "non-alpha name expected undef");
      else
        undef(name);
    }
}

void undef(char *s)
{
  int h;
  struct nlist *prev, *np;

  prev = NULL;
  h = hash(s);

  for (np = hashtab[h]; np != NULL; np = np->next)
    {
      if (strcmp(s, np->name) == 0)
        break;
      prev = np;
    }

  if (np != NULL)
    {
      if (prev == NULL)
        hashtab[h] = np->next;
      else
        prev->next = np->next;
      free((void *)np->name);
      free((void *)np->defn);
      free((void *) np);
    }
}

// skip whitespaces and blanks

void skipblanks()
{
  int c;
  while ((c = getch()) == ' ' || c == '\t')
    ;
  ungetch(c);
}


void buf_error(int c, char *s)
{
  printf("error:%s", s);
  while (c != EOF && c != '\n')
    c = getch();
}
