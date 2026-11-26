#ifndef OPERATORS_H
#define OPERATORS_H

/* Operators are identified by their name (e.g. "+" or "sin"). Each operator
 * has an arity (1 or 2) and an evaluation function taking two double
 * arguments (the second one being ignored for unary operators).
 *
 * The following operators are initially available: "+", "-", "*", "/",
 * "sin", "cos", "exp" and "sqrt". They are "protected": they return a finite
 * value whatever their arguments (a / 0 returns 1, sqrt(a) returns
 * sqrt(|a|) and exp(a) returns exp(min(a, 50))).
 *
 * New operators can be added with opRegister.
 *
 * opInit must be called before any other function of this module, and
 * opFree at the end of the program.
 */

/* Initializes the module: creates the table of operators and adds the
 * built-in operators. */
void opInit(void);

/* Frees the table of operators. */
void opFree(void);

/* Returns 1 if an operator of the given name exists, 0 otherwise. */
int opExists(const char *name);

/* Returns the arity (1 or 2) of the operator of the given name. Exits with
 * an error message if there is no such operator. */
int opArity(const char *name);

/* Returns the value of the operator of the given name applied to a (and b
 * if the operator is binary, b being ignored otherwise). Exits with an
 * error message if there is no such operator. */
double opApply(const char *name, double a, double b);

/* Adds an operator of the given name and arity (1 or 2), whose value is
 * computed by the function eval. If an operator of this name already exists,
 * its arity and evaluation function are replaced. The name is not copied:
 * the string must remain valid until opFree is called (a string literal is
 * fine). */
void opRegister(const char *name, int arity, double (*eval)(double, double));

#endif
