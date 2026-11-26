#include <stdlib.h>
#include <math.h>
#include "Random.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

double randUniform(void)
{
    return rand() / ((double)RAND_MAX + 1.0);
}

int randInt(int n)
{
    return (int)(randUniform() * n);
}

double randNormal(void)
{
    // Box-Muller transform
    double u1 = 1.0 - randUniform(); // in (0,1]
    double u2 = randUniform();
    return sqrt(-2.0 * log(u1)) * cos(2.0 * M_PI * u2);
}
