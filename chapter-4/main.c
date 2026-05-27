#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "common.h"

/*Variable for buffer implementation*/
char bufsize[BUFSIZE];
int bufp = 0;

/*Variable for stack implementation*/
int sp = 0;
double val[BUFSIZE];

/*Main entry for our polish calculator*/
int main(int argc, char **argv)
{
  int type;
  double op;
  char s[BUFSIZE];

  while((type = getop(s)) != EOF)
    {
      switch(type)
        {
        case NUMBER:
          push(atof(s));
          break;
        case '+':
          push(pop() + pop());
          break;
        case '*':
          push(pop() * pop());
          break;
        case '-':
          op = pop();
          push(pop() - op);
          break;
        case '/':
          op = pop();
          if(op != 0.0)
            push(pop() / op);
          else
            printf("error: zero divisor\n");
          break;
        case '\n':
          printf("\t%.8g\n", pop());
          break;
        default:
          printf("error: %s unknown command\n",s);
          break;
        }
    }

  exit(0);
}

/*getop: get next character or numeric operand*/
int getop(char *s)
{
  int i, c;
  while ((s[0] = c = getch()) == ' ' || c  == '\t');
  ;

  s[1] = '\0';

  if (!isdigit(c) && c != '.')
    return c;

  i = 0;
  if (isdigit(c))
    while (isdigit(s[++i] = c = getch()))
      ;
  if (c == '.')
    {
      s[i++] = c;
      while (isdigit(s[++i] = c = getch()))
        ;
    }

  s[i] = '\0';
  if(c != EOF)
    ungetch(c);
  return NUMBER;
}

/*STACK IMPLEMENTATION*/
void push(double f)
{
  if (sp < BUFSIZE)
    val[sp++] = f;
  else
    printf("error:%f stack full, can't push\n",f);
}

double pop(void)
{
  if (sp > 0)
    return val[--sp];
  else
    {
      printf("error:%d stack empty\n",sp);
      return 0.0;
    }
}

/*BUFFER IMPLEMENTATION*/

int getch(void)
{
  return (bufp > 0) ? bufsize[--bufp] : getchar();
}

void ungetch(int c)
{
  if (bufp >= BUFSIZE)
    printf("stack overflown");
  else
    bufsize[bufp++] = c;
}
