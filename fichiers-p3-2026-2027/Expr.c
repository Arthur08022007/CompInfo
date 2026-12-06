#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "Expr.h"
#include "Random.h"

typedef struct BTNode_t BTNode;

struct Expr_t{
    BTNode *root;  
    int size;
};
struct BTNode_t {
    BTNode *parent;
    BTNode *left;
    BTNode *right;
    int data;
};

Expr  *exprCreate(void) {
  Expr *tree = malloc(sizeof(Expr));
  if (!tree)
    terminate("Expr can not be created");
  tree->root = NULL;
  tree->size = 0;
  return tree;
}


Expr *exprConst(double value){
    Expr *expr=exprCreate();
    

}
