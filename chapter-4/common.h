#ifndef LIB_H
#define LIB_H

#define BUFSIZE 100
#define NUMBER '0'


extern int getop(char s[]);
extern void push(double);
extern double pop(void);
extern int getch(void);
extern void ungetch(int);

#endif
