#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "globals.h"

#define MAXTOKEN 100


int tokentype; // type of last token
char token[TOKEN]; // last token string
char name[TOKEN]; // identifier name
char datatype[TOKEN]; // datatype: char, int, short, long, float, double, void
char out[1000]; // output string

void dcl()
{

  int ns;

  for (ns = 0; get_token() == '*';)
    ns++;
  dircl();
  while (ns-- > 0)
    strcat(out, " pointer to");
}

void dircl(void)
{

  int type;

  if (tokentype == '(')
    {
      dcl();
      if (tokentype != ')')
        printf("error: missing )\n");
    }
  else if (tokentype == NAMES)
    strcpy(name, token);
  else
    printf("error: expected name or (dcl)\n");

  while ((type = get_token()) == PARENS || type == BRACKETS)
    if (type == PARENS)
      strcat(out, " function returning");
    else
      {
        strcat(out, " array");
        strcat(out, token);
        strcat(out, " of");
      }
}
int main()
{

  while (get_token() != EOF)
    {
      strcpy(datatype, token);
      if (!is_valid_datatype(datatype))
        {
          printf("error: datatype unknown %s\n", datatype);
          while (get_token() != '\n')
            ;
        }
      else
        {
          out[0] = '\0';
          dcl();
          if (tokentype != '\n')
            {
              printf("syntax error: %c\n", tokentype);
              while (get_token() != '\n')
                ;
            }
          else
            printf("%s %s %s\n", name, out, datatype);
        }
    }
  return 0;
}

int get_token(void)
{
  int c;
  char *p = token;

  while ((c = getch()) == ' ' || c == '\t')
    ;
  if (c == '(')
    {

      // consume blanks after opening parenthesis
      while ((c = getch()) == ' ' || c == '\t')
        ;

      if (c == ')')
        {
          strcpy(token, "()");
          return tokentype = PARENS;
        }
      else
        {
          ungetch(c);
          return tokentype = '(';
        }
    }
  else if (c == '[')
    {

      // consume blanks after opening bracket
      while ((c = getch()) == ' ' || c == '\t')
        ;
      ungetch(c);

      for (*p++ = '['; (*p++ = getch()) != ']';)
        ;
      *p = '\0';
      return tokentype = BRACKETS;
    }
  else if (isalpha(c))
    {
      for (*p++ = c; isalnum(c = getch());)
        *p++ = c;
      *p = '\0';
      ungetch(c);
      return tokentype = NAMES;
    }
  else
    return tokentype = c;
}

int is_valid_datatype(char *datatype)
{
  return strcmp(datatype, "char") == 0 ||
         strcmp(datatype, "short") == 0 ||
         strcmp(datatype, "int") == 0 ||
         strcmp(datatype, "long") == 0 ||
         strcmp(datatype, "float") == 0 ||
         strcmp(datatype, "double") == 0 ||
         strcmp(datatype, "void") == 0;
}
