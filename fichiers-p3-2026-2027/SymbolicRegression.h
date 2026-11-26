#ifndef SYMBOLIC_REGRESSION_H
#define SYMBOLIC_REGRESSION_H

#include "Expr.h"
#include "Dataset.h"

/* Parameters of the genetic algorithm. */
typedef struct SRParams_t
{
    int populationSize;   // number of expressions in the population
    int nbGenerations;    // number of generations
    int initialDepth;     // maximum depth of the initial random expressions
    int maxSize;          // maximum number of nodes of an expression
    int tournamentSize;   // number of candidates in a tournament
    double crossoverRate; // probability to create a child by crossover
    double mutationRate;  // probability to create a child by subtree mutation
                          // (otherwise: by perturbation of its constants)
    double parsimony;     // penalty per node in the fitness
} SRParams;

/* Returns default parameters. */
SRParams srDefaultParams(void);

/* ------------------------------------------------------------------------
 * MSE
 * ------------------------------------------------------------------------ */

/* Returns the mean squared error of e on ds, i.e. the mean over all samples
 * of (e(inputs) - output)^2. */
double srMSE(Expr *e, Dataset *ds);

/* ------------------------------------------------------------------------
 * Selection and variation
 * ------------------------------------------------------------------------
 * The functions below never modify their arguments: they return new
 * expressions (to be freed by the caller). */

/* Returns the index of the individual selected by a tournament of size k
 * among the n individuals whose fitnesses are given: k indices are drawn at
 * random (with replacement) and the one with the smallest fitness is
 * returned. */
int srTournament(double *fitness, int n, int k);

/* Returns a copy of p1 in which a random subtree is replaced by a copy of a
 * random subtree of p2. */
Expr *srCrossover(Expr *p1, Expr *p2);

/* Returns a copy of p in which a random subtree is replaced by a random
 * expression of depth at most 2 (see exprRandom). */
Expr *srMutation(Expr *p, char **varNames, int nbVars, char **ops, int nbOps);

/* Returns a copy of p in which a random value drawn from a normal
 * distribution of mean 0 and standard deviation sigma is added to each
 * constant, sigma being drawn at random among 1, 0.1, 0.01 and 0.001. */
Expr *srPerturbation(Expr *p);

/* ------------------------------------------------------------------------
 * Populations
 * ------------------------------------------------------------------------

 * Returns a new array of params->populationSize random expressions,
 * expression i having a depth at most 1 + (i % params->initialDepth). */
Expr **srInitPopulation(char **varNames, int nbVars, char **ops, int nbOps,
                        SRParams *params);

/* Returns a new child of the population pop of params->populationSize
 * expressions whose fitnesses are given: a parent is selected by
 * tournament and, with probability params->crossoverRate, crossed over with
 * a second parent selected by tournament, with probability
 * params->mutationRate, mutated and otherwise, perturbed. If the result has
 * more than params->maxSize nodes, a copy of the (first) parent is returned
 * instead. */
Expr *srChild(Expr **pop, double *fitness, char **varNames, int nbVars,
              char **ops, int nbOps, SRParams *params);

/* ------------------------------------------------------------------------
 * Main algorithm
 * ------------------------------------------------------------------------ */

/* Runs the symbolic regression on ds with the nbOps operators whose names
 * are in ops and returns the best expression found (to be freed by the
 * caller). */
Expr *srRun(Dataset *ds, char **ops, int nbOps, SRParams p);

#endif
