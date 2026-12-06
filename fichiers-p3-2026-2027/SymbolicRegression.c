#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "SymbolicRegression.h"
#include "Random.h"
#include "Expr.h"
#include "Dataset.h"
#include "Dict.h"

/* Returns default parameters. */
SRParams srDefaultParams(){
    SRParams p;
    p.populationSize = 1000;
    p.nbGenerations = 100;
    p.initialDepth = 4;
    p.maxSize = 40;
    p.tournamentSize = 5;
    p.crossoverRate = 0.7;
    p.mutationRate = 0.2;
    p.parsimony = 0.001;
    return p;
}

/* ------------------------------------------------------------------------
 * MSE
 * ------------------------------------------------------------------------ */

/* Returns the mean squared error of e on ds, i.e. the mean over all samples
 * of (e(inputs) - output)^2. */
double srMSE(Expr *e, Dataset *ds){
    double mse = 0.0;
    int nbSamples = dsNbSamples(ds);
    for (int i = 0; i < nbSamples; i++) {
        double *inputs = dsInputs(ds, i);
        double output = dsOutputs(ds, i);
        Dict *values = dictCreate(dsNbVars(ds));
        for (int j = 0; j < dsNbVars(ds); j++) {
            dictInsert(values, dsVarNames(ds, j), &inputs[j]);
        }
        double prediction = exprEval(e, values);
        mse += (prediction - output) * (prediction - output);
        dictFree(values);
    }
    return mse / nbSamples;
}

/* ------------------------------------------------------------------------
 * Selection and variation
 * ------------------------------------------------------------------------
 * The functions below never modify their arguments: they return new
 * expressions (to be freed by the caller). */

/* Returns the index of the individual selected by a tournament of size k
 * among the n individuals whose fitnesses are given: k indices are drawn at
 * random (with replacement) and the one with the smallest fitness is
 * returned. */
int srTournament(double *fitness, int n, int k){
    int bestIndex = randInt(n);
    for (int i = 1; i < k; i++) {
        int index = randInt(n);
        if (fitness[index] < fitness[bestIndex]) {
            bestIndex = index;
        }
    }
    return bestIndex;
}

/* Returns a copy of p1 in which a random subtree is replaced by a copy of a
 * random subtree of p2. */
Expr *srCrossover(Expr *p1, Expr *p2){
    Expr *child = exprCopy(p1);
    Expr *subtree = exprRandomSubtree(p2);
    exprReplaceRandomSubtree(child, subtree);
    exprFree(subtree);
    return child;
}

/* Returns a copy of p in which a random subtree is replaced by a random
 * expression of depth at most 2 (see exprRandom). */
Expr *srMutation(Expr *p, char **varNames, int nbVars, char **ops, int nbOps){
    Expr *child = exprCopy(p);
    Expr *subtree = exprRandom(varNames, nbVars, ops, nbOps, 2);
    exprReplaceRandomSubtree(child, subtree);
    exprFree(subtree);
    return child;
}

/* Returns a copy of p in which a random value drawn from a normal
 * distribution of mean 0 and standard deviation sigma is added to each
 * constant, sigma being drawn at random among 1, 0.1, 0.01 and 0.001. */
Expr *srPerturbation(Expr *p){
    Expr *child = exprCopy(p);
    double sigma;
    int r = randInt(4);
    if (r == 0) {
        sigma = 1.0;
    } else if (r == 1) {
        sigma = 0.1;
    } else if (r == 2) {
        sigma = 0.01;
    } else {
        sigma = 0.001;
    }
    exprPerturbConstants(child, sigma);
    return child;
}

/* ------------------------------------------------------------------------
 * Populations
 * ------------------------------------------------------------------------

 * Returns a new array of params->populationSize random expressions,
 * expression i having a depth at most 1 + (i % params->initialDepth). */
Expr **srInitPopulation(char **varNames, int nbVars, char **ops, int nbOps,SRParams *params){
    Expr **pop = malloc(params->populationSize * sizeof(Expr *));
    for (int i = 0; i < params->populationSize; i++) {
        int depth = 1 + (i % params->initialDepth);
        pop[i] = exprRandom(varNames, nbVars, ops, nbOps, depth);
    }
    return pop;
}

/* Returns a new child of the population pop of params->populationSize
 * expressions whose fitnesses are given: a parent is selected by
 * tournament and, with probability params->crossoverRate, crossed over with
 * a second parent selected by tournament, with probability
 * params->mutationRate, mutated and otherwise, perturbed. If the result has
 * more than params->maxSize nodes, a copy of the (first) parent is returned
 * instead. */
Expr *srChild(Expr **pop, double *fitness, char **varNames, int nbVars,
              char **ops, int nbOps, SRParams *params){
    int parent1Index = srTournament(fitness, params->populationSize, params->tournamentSize);
    Expr *parent1 = pop[parent1Index];
    Expr *child;
    double r = (double)rand() / RAND_MAX;
    if (r < params->crossoverRate) {
        int parent2Index = srTournament(fitness, params->populationSize, params->tournamentSize);
        Expr *parent2 = pop[parent2Index];
        child = srCrossover(parent1, parent2);
    } else if (r < params->crossoverRate + params->mutationRate) {
        child = srMutation(parent1, varNames, nbVars, ops, nbOps);
    } else {
        child = srPerturbation(parent1);
    }
    if (exprSize(child) > params->maxSize) {
        exprFree(child);
        child = exprCopy(parent1);
    }
    return child;
}

/* ------------------------------------------------------------------------
 * Main algorithm
 * ------------------------------------------------------------------------ */

/* Runs the symbolic regression on ds with the nbOps operators whose names
 * are in ops and returns the best expression found (to be freed by the
 * caller). */
Expr *srRun(Dataset *ds, char **ops, int nbOps, SRParams p){
    int nbVars = dsNbVars(ds);
    char **varNames = dsVarNames(ds);
    Expr **pop = srInitPopulation(varNames, nbVars, ops, nbOps, &p);
    double *fitness = malloc(p.populationSize * sizeof(double));
    for (int i = 0; i < p.populationSize; i++) {
        fitness[i] = srMSE(pop[i], ds) + p.parsimony * exprSize(pop[i]);
    }
    for (int gen = 0; gen < p.nbGenerations; gen++) {
        Expr **newPop = malloc(p.populationSize * sizeof(Expr *));
        for (int i = 0; i < p.populationSize; i++) {
            newPop[i] = srChild(pop, fitness, varNames, nbVars, ops, nbOps, &p);
        }
        for (int i = 0; i < p.populationSize; i++) {
            exprFree(pop[i]);
        }
        free(pop);
        pop = newPop;
        for (int i = 0; i < p.populationSize; i++) {
            fitness[i] = srMSE(pop[i], ds) + p.parsimony * exprSize(pop[i]);
        }
    }
    int bestIndex = 0;
    for (int i = 1; i < p.populationSize; i++) {
        if (fitness[i] < fitness[bestIndex]) {
            bestIndex = i;
        }
    }
    Expr *bestExpr = exprCopy(pop[bestIndex]);
    for (int i = 0; i < p.populationSize; i++) {
        exprFree(pop[i]);
    }
    free(pop);
    free(fitness);
    return bestExpr;
}

