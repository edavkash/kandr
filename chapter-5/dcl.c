#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "globals.h"


int undcl();
int tokentype; /*type last of last token*/
char out[BUFSIZE];
char name[TOKEN]; /*name of identifier*/
char token[TOKEN];/*last token string*/
char datatype[TOKEN];/*data type = char, int, etc.*/

/*dcl: parse declarator*/

void dcl()
{
  int ns;
  for (ns = 0; get_token() == '*';)
    ns++;
  dircl();
  while (ns-- > 0)
    strcat(out,"pointer to") ;
}

/*dircl: parse a direct declarator */

void dircl()
{

  int type;
  if (tokentype == '(')
    {
      dcl();
      if (tokentype != ')')
        printf("error bracket mismatched\n");
    }
  else if (tokentype == NAMES)
    strcpy(name, token);
  else
    printf("error expected name or (dcl)\n");
  while ((type = get_token()) == PARENS || type == BRACKETS)
    if (type == PARENS)
      strcat(out, "function returning ");
    else
      {
        strcat(out," array ");
        strcat(out,token );
        strcat(out," of ");
      }
}


int main()
{

#ifdef UNDCL
  while (get_token() != EOF) /*1st token on line*/
    {
      strcpy(datatype, token); /* is the datatype*/
      out[0] = '\0';
      dcl(); /*parse rest of line*/
      if (tokentype != '\n')
        printf("%d:syntax error\n", tokentype);
      printf("%s: %s %s\n",name,out, datatype);
    }
#else
  undcl();
#endif
  exit(0);
}


int undcl(void)
{
  int type;
  char temp[TOKEN];
  while (get_token() != EOF)
    {
      strcpy(out,token);
      while((type = get_token()) != '\n' && type != EOF )
        if((type == PARENS || type == BRACKETS))
          strcat(out,token);
        else if (type == '*')
          {
            sprintf(temp,"(*%s)",out);
            strcat(out,temp);
          }
        else if (type == NAMES)
          {
            sprintf(temp, "%s %s", token, out);
            strcat(out, temp);
            printf("%s",temp);
          }
        else
          {
            printf("invalid input at: %s\n", token);
          }
    }

  exit (0);
}


int get_token()
{
  int c;
  char *p = token;


  while ((c = getch()) == ' ' || c == '\t')
    ;
  if (c == '(')
    {
      if ((c = getch()) == ')')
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
      for (*p++ = c; (*p++ = getch()) != ']';)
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
