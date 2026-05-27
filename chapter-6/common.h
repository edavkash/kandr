#ifndef LIB
#define LIB
#include <stdarg.h>
#include <stdlib.h>
#include <fcntl.h>
#include <ctype.h>
#include <string.h>

#define MAXWORD 100
#define HASHSIZE 512
#define BUFSIZE 1024

struct nlist
{
  struct nlist *next;
  char *name;
  char *defn;
};

struct tnode
{
  char *word;
  int count;
  struct tnode *left;
  struct tnode *right;
};

typedef struct tnode treenode;

struct key
{
  char *keyword;
  int keycount;
};

extern void undef(char *);
extern int getch();
extern void ungetch(int);
extern treenode*addtree(treenode*, char *);
extern treenode*talloc(void);
extern int getword(char *word, int lim);
extern void treeprint(treenode*);
extern void buf_error(int, char *);
extern void skipblanks(void);
extern void getdef(void );
extern void ungets(char *s);
extern int bin_search(char *, struct key *, int);
extern struct key *binsearch(char *, struct key *, int);
#endif
