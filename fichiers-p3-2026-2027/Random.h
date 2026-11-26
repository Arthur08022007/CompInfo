#ifndef RANDOM_H
#define RANDOM_H

/* Small helpers around rand(). Call srand(seed) once at the beginning of the
 * program to obtain reproducible results. */

/* Returns a random double uniformly distributed in [0,1). */
double randUniform(void);

/* Returns a random integer uniformly distributed in {0, ..., n-1}. */
int randInt(int n);

/* Returns a random double drawn from a normal distribution N(0,1). */
double randNormal(void);

#endif
