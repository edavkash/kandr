#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "common.h"

int main()
{
  treenode*root;
  char word[BUFSIZE];
  root = NULL;

  while (getword(word, BUFSIZE) != EOF)
    if (isalpha(word[0]))
      root = addtree(root, word);
  treeprint(root);
  return 0;
}

treenode *addtree(treenode*ptr, char *word)
{
  int cond;
  if (ptr == NULL)
    {
      ptr = talloc();
      ptr->word = strdup(word);
      ptr->count = 1;
      ptr->left = ptr->right = NULL;
    }
  else if ((cond = strcmp(word, ptr->word)) == 0)
    ptr->count++;
  else if (cond < 0)
    ptr->left = addtree(ptr->left, word);
  else
    ptr->right = addtree(ptr->right, word);
  return ptr;
}

treenode*talloc()
{
  return (treenode*)malloc(sizeof(struct tnode));
}

void treeprint(treenode*ptr)
{
  if (ptr != NULL)
    {
      treeprint(ptr->left);
      printf("%4d %s\n", ptr->count, ptr->word);
      treeprint(ptr->right);
    }
}
