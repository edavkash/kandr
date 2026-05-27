#ifndef GLOBAL_H
#define GLOBAL_H

#define TOKEN 100
#define BUFSIZE 1000

enum
{
  NAMES,
  PARENS,
  BRACKETS
};

extern void dcl (void);
extern void dircl (void);
extern int get_token(void);
extern int getch();
extern void ungetch(int);
extern int is_valid_datatype(char *datatype);
#endif
