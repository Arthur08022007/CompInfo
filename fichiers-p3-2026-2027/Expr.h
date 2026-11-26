#ifndef EXPR_H
#define EXPR_H

#include <stdio.h>
#include "Dict.h"
#include "Operators.h"

/* ------------------------------------------------------------------------
 * Expressions
 * ------------------------------------------------------------------------
 * An expression is a binary tree. A leaf is a constant or a variable, an
 * internal node is an operator, identified by its name (see Operators.h). A
 * unary operator has its argument as left child and no right child.
 *
 * The nodes of an expression are numbered from 0 to exprSize(e) - 1 in
 * prefix order: the root is node 0, then come the nodes of its left subtree
 * and then the nodes of its right subtree. For example, the nodes of
 * (x + 2) * sin(y) are numbered: * (0), + (1), x (2), 2 (3), sin (4), y (5).
 */

typedef struct Expr_t Expr;

/* Creates an expression made of a single constant. */
Expr *exprConst(double value);

/* Creates an expression made of a single variable. The name is not copied:
 * the string must remain valid as long as the expression is used. */
Expr *exprVar(const char *name);

/* Creates the expression op(left) if op is unary (right must then be NULL)
 * or (left op right) if op is binary, op being the name of an existing
 * operator (exits with an error message otherwise). The name is not copied:
 * the string must remain valid as long as the expression is used. The
 * arguments left and right become part of the new expression: they must not
 * be used or freed anymore by the caller. */
Expr *exprOp(const char *op, Expr *left, Expr *right);

/* Frees the expression. */
void exprFree(Expr *e);

/* Returns a copy of the expression. */
Expr *exprCopy(Expr *e);

/* Returns the number of nodes of the expression. */
int exprSize(Expr *e);

/* Prints the expression in infix notation with parentheses around each
 * binary operation, e.g. ((x + 2) * sin(y)). */
void exprPrint(Expr *e, FILE *fp);

/* Returns the value of the expression. The value of a variable of name v is
 * *(double *)dictSearch(values, v). */
double exprEval(Expr *e, Dict *values);

/* Returns a random expression of depth at most maxDepth (a leaf has depth
 * 0). The leaves are variables taken among the nbVars names of varNames or
 * random constants. The internal nodes are operators taken among the nbOps
 * operator names of ops. */
Expr *exprRandom(int maxDepth, char **varNames, int nbVars,
                 char **ops, int nbOps);

/* Returns a copy of the subtree of e rooted at node k (0 <= k < size). */
Expr *exprSubtree(Expr *e, int k);

/* Replaces the subtree of e rooted at node k (0 <= k < size) by sub and
 * returns the resulting expression. The replaced subtree is freed. sub
 * becomes part of the result: it must not be used anymore by the caller. */
Expr *exprReplace(Expr *e, int k, Expr *sub);

/* Adds to each constant of e a random value drawn from a normal
 * distribution of mean 0 and standard deviation sigma. */
void exprPerturbConstants(Expr *e, double sigma);

/* (Bonus) Simplifies e by replacing each subtree that contains no variable
 * by the constant equal to its value, and returns the result. e must not
 * be used anymore by the caller (use the returned expression instead). 
 * Any additional simplifications can be applied as soon as they do not
 * change the value of the expression and reduce or keep constant the number
 * of nodes. For instance, 1*b, a*0, and b/1 can be simplified respectively
 * in b, 0, and b. */
Expr *exprSimplify(Expr *e);

#endif
