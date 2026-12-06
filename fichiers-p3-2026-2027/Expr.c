#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "Expr.h"
#include "Random.h"
#include "Operators.h"


typedef struct BTNode {
    int type; //O si valeur 1 si var et 2 si operateur
    double value;

    const char *name;
    struct BTNode *left;
    struct BTNode *right;
    struct BTNode *parent;
} BTNode;

struct Expr_t {
    BTNode *root;
    int size;
};

static void terminate(const char *message)
{
    fprintf(stderr, "%s\n", message);
    exit(EXIT_FAILURE);
}

static BTNode *subRandom(int d, char **varNames, int nbVars, char **ops,int nbOps, Expr *e);

static BTNode *createNode(int type, const char *name, double value)
{
    BTNode *n = malloc(sizeof(BTNode));
    if (!n)
        return NULL;
    if (type == 0) {
        n->type = 0;
        n->name = NULL;
    } else if (type == 1) {
        n->type = 1;
        n->name = name;
    } else if (type == 2) {
        n->type = 2;
        n->name = name;
    }
    n->value = value;
    n->left = NULL;
    n->right = NULL;
    n->parent = NULL;
    return n;
}


static Expr  *exprCreate(void) {
  Expr *tree = malloc(sizeof(Expr));
  if (!tree)
    return NULL;
  tree->root = NULL;
  tree->size = 0;
  return tree;
}


Expr *exprConst(double value){
    Expr *expr=exprCreate();
    BTNode *node=createNode(0,NULL,value);
    expr->root=node;
    expr->size=1;
    return expr;
}

Expr *exprVar(const char *name){
    Expr *expr=exprCreate();
    BTNode *node=createNode(1,name,0);
    expr->root=node;
    expr->size=1;
    return expr;
}

Expr *exprOp(const char *op, Expr *left, Expr *right){
    int arity = opArity(op);
    Expr *expr=exprCreate();
    BTNode *node=createNode(2,op,0);
    node->left=left->root;
    node->right=arity == 2 ? right->root : NULL;
    left->root->parent=node;
    if (arity == 2)
        right->root->parent=node;
    expr->root=node;
    expr->size=1+left->size+(arity == 2 ? right->size : 0);
    free(left);
    if (arity == 2)
        free(right);
    return expr;
}

static void FreeNodesRec(BTNode *n)
{
    if (!n)
        return;
    FreeNodesRec(n->left);
    FreeNodesRec(n->right);
    free(n);
}

void exprFree(Expr *e)
{
    FreeNodesRec(e->root);
    free(e);
}

static BTNode *copyNode(BTNode *node) {
    if (!node)
        return NULL;
    BTNode *newNode = createNode(node->type, node->name, node->value);
    newNode->left = copyNode(node->left);
    newNode->right = copyNode(node->right);
    if (newNode->left)
        newNode->left->parent = newNode;
    if (newNode->right)
        newNode->right->parent = newNode;
    return newNode;
}

/* Returns a copy of the expression. */
Expr *exprCopy(Expr *e){
    Expr *copy = exprCreate();
    copy->size = e->size;



    copy->root = copyNode(e->root);
    return copy;
}

/* Returns the number of nodes of the expression. */
int exprSize(Expr *e){
    return e->size;
}

/* Prints the expression in infix notation with parentheses around each
 * binary operation, e.g. ((x + 2) * sin(y)). */
static void nodePrint(BTNode *n, FILE *fp){
    if (n->type==0){
        fprintf(fp, "(%g)", n->value);
    } else if (n->type == 1){
        fprintf(fp, "%s", n->name);
    } else {
        int arity = opArity(n->name);
        if (arity == 1){
            fprintf(fp, "%s(",n->name);
            nodePrint(n->left,fp);
            fprintf(fp,")");

        }else{
            fprintf(fp, "(");
            nodePrint(n->left, fp);
            fprintf(fp, " %s ", n->name);
            nodePrint(n->right, fp);
            fprintf(fp, ")");
        }
    }
}




void exprPrint(Expr *e, FILE *fp){
    nodePrint(e->root, fp);
}

/* Returns the value of the expression. The value of a variable of name v is
 * *(double *)dictSearch(values, v). */

static double nodeEval(BTNode *n, Dict *values){
    if (n->type==0){
        return n->value;
    } else if (n->type == 1){
        return *(double *)dictSearch(values, n->name);
    } else {
        int arity = opArity(n->name);
        if (arity == 1){
            return opApply(n->name,nodeEval(n->left,values),0);

        }else{
            return opApply(n->name,nodeEval(n->left,values),nodeEval(n->right,values));
        }
    }
}
double exprEval(Expr *e, Dict *values){
    return nodeEval(e->root, values);
}

static int nodeCount(BTNode *node)
{
    if (!node)
        return 0;
    return 1 + nodeCount(node->left) + nodeCount(node->right);
}

static BTNode *nodeAtIndex(BTNode *node, int target, int *index)
{
    if (!node)
        return NULL;
    if ((*index)++ == target)
        return node;

    BTNode *found = nodeAtIndex(node->left, target, index);
    if (found)
        return found;
    return nodeAtIndex(node->right, target, index);
}

/* Returns a random expression of depth at most maxDepth (a leaf has depth
 * 0). The leaves are variables taken among the nbVars names of varNames or
 * random constants. The internal nodes are operators taken among the nbOps
 * operator names of ops. */
static BTNode *randomSheet(char **varNames, int nbVars){
    int randVar=randInt(10);
    if(randVar<6){
        int idx=randInt(nbVars);
        return createNode(1,varNames[idx],0.0);

    }else{
        int randVar=randInt(2);
        if(randVar){
            return createNode(0,"0",randInt(11)-5);
        }else{
            return createNode(0,"0",(randUniform()-0.5)*10.0);
        }

    }
}
static BTNode *randomOp(int d, char **varNames, int nbVars,char **ops, int nbOps, Expr *e){
    int randOperator=randInt(nbOps);// trouver l'opérateur correspondant au numéro aléatoire
    const char *opName=ops[randOperator];

    BTNode *node=createNode(2,opName,0);
    node->left=subRandom(d-1,varNames,nbVars,ops,nbOps,e);
    if(node->left){
        node->left->parent=node;
        e->size++;
    }
    if(opArity(opName)==2){
        node->right=subRandom(d-1,varNames,nbVars,ops,nbOps,e);
        if(node->right){
            node->right->parent=node;
            e->size++;
        }
    }

    return node;

}
static BTNode *subRandom(int d, char **varNames, int nbVars,char **ops, int nbOps, Expr *e){
    if(d==0){
        return randomSheet(varNames, nbVars);
    }

    int randVar=randInt(10);
    if(randVar<3){
        return randomSheet(varNames, nbVars);
    }else{
        return randomOp(d,varNames,nbVars,ops,nbOps,e);
    }
}
Expr *exprRandom(int maxDepth, char **varNames, int nbVars,char **ops, int nbOps){
    Expr *e=exprCreate();
    e->root=subRandom(maxDepth, varNames, nbVars, ops, nbOps,e);
    e->size=nodeCount(e->root);
    return e;
}

/* Returns a copy of the subtree of e rooted at node k (0 <= k < size). */
Expr *exprSubtree(Expr *e, int k){
    if (k < 0 || k >= e->size)
        terminate("Invalid subtree index.");

    int index = 0;
    BTNode *node = nodeAtIndex(e->root, k, &index);
    if (!node)
        terminate("Subtree not found.");

    Expr *subtree = exprCreate();
    subtree->root = copyNode(node);
    subtree->size = nodeCount(subtree->root);
    return subtree;
}

/* Replaces the subtree of e rooted at node k (0 <= k < size) by sub and
 * returns the resulting expression. The replaced subtree is freed. sub
 * becomes part of the result: it must not be used anymore by the caller. */
Expr *exprReplace(Expr *e, int k, Expr *sub){
    if (k < 0 || k >= e->size)
        terminate("Invalid subtree index.");

    int index = 0;
    BTNode *node = nodeAtIndex(e->root, k, &index);
    if (!node)
        terminate("Subtree not found.");

    int removedSize = nodeCount(node);
    int newSize = sub->size;
    if (node->parent != NULL) {
        if (node->parent->left == node)
            node->parent->left = sub->root;
        else
            node->parent->right = sub->root;
        sub->root->parent = node->parent;
    } else {
        e->root = sub->root;
        sub->root->parent = NULL;
    }

    e->size += newSize - removedSize;
    FreeNodesRec(node);
    free(sub);
    return e;
}

/* Adds to each constant of e a random value drawn from a normal
 * distribution of mean 0 and standard deviation sigma. */
void exprPerturbConstants(Expr *e, double sigma){
    if (e->root->type==0){
        e->root->value+=randNormal()*sigma;
    } else if (e->root->type==2) {
        Expr *left=exprCreate();
        left->root=e->root->left;
        exprPerturbConstants(left,sigma);
        free(left);

        if (opArity(e->root->name)==2){
            Expr *right=exprCreate();
            right->root=e->root->right;
            exprPerturbConstants(right,sigma);
            free(right);
        }
    }
}

static int simplifyNode(BTNode *node)
{
    if (node->type == 0)
        return 0;
    if (node->type == 1)
        return 1;

    int arity = opArity(node->name);
    int hasVariable = simplifyNode(node->left);
    if (arity == 2)
        hasVariable |= simplifyNode(node->right);
    if (hasVariable)
        return 1;

    double value = opApply(node->name, node->left->value,
                           arity == 2 ? node->right->value : 0.0);
    FreeNodesRec(node->left);
    FreeNodesRec(node->right);
    node->type = 0;
    node->value = value;
    node->name = NULL;
    node->left = NULL;
    node->right = NULL;
    return 0;
}

/* (Bonus) Simplifies e by replacing each subtree that contains no variable
 * by the constant equal to its value, and returns the result. e must not
 * be used anymore by the caller (use the returned expression instead). 
 * Any additional simplifications can be applied as soon as they do not
 * change the value of the expression and reduce or keep constant the number
 * of nodes. For instance, 1*b, a*0, and b/1 can be simplified respectively
 * in b, 0, and b. */
Expr *exprSimplify(Expr *e)
{
    simplifyNode(e->root);
    e->size = nodeCount(e->root);
    return e;
}
