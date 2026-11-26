#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#include "Dataset.h"
#include "Expr.h"
#include "Operators.h"
#include "SymbolicRegression.h"

#define MAX_OPS 20

/* Example of custom operator: protected logarithm (log(|a|), 0 if a = 0) */
static double protectedLog(double a, double b)
{
    (void)b;
    return a == 0.0 ? 0.0 : log(fabs(a));
}

static void usage(char *prog)
{
    fprintf(stderr,
            "Usage: %s datafile [-o 'operators'] [-g generations] [-p population]"
            " [-s seed]\n"
            "  operators: comma separated list among +,-,*,/,sin,cos,exp,log,"
            "sqrt\n"
            "             (default: +,-,*,/)\n",
            prog);
    exit(EXIT_FAILURE);
}

int main(int argc, char **argv)
{
    if (argc < 2 || argc % 2 != 0)
        usage(argv[0]);

    SRParams params = srDefaultParams();
    char opString[1000] = "+,-,*,/";
    unsigned int seed = time(NULL);

    for (int i = 2; i < argc; i += 2)
    {
        if (strcmp(argv[i], "-o") == 0)
            snprintf(opString, sizeof(opString), "%s", argv[i + 1]);
        else if (strcmp(argv[i], "-g") == 0)
            params.nbGenerations = atoi(argv[i + 1]);
        else if (strcmp(argv[i], "-p") == 0)
            params.populationSize = atoi(argv[i + 1]);
        else if (strcmp(argv[i], "-s") == 0)
            seed = atoi(argv[i + 1]);
        else
            usage(argv[0]);
    }
    srand(seed);

    opInit();
    opRegister("log", 1, protectedLog);

    char *ops[MAX_OPS];
    int nbOps = 0;
    for (char *tk = strtok(opString, ","); tk && nbOps < MAX_OPS;
         tk = strtok(NULL, ","))
    {
        ops[nbOps] = tk;
        if (!opExists(tk))
        {
            fprintf(stderr, "Unknown operator: %s\n", tk);
            exit(EXIT_FAILURE);
        }
        nbOps++;
    }

    Dataset *ds = dsLoad(argv[1]);
    printf("%d samples, %d inputs, seed %u\n", dsNbSamples(ds), dsNbInputs(ds),
           seed);

    clock_t start = clock();
    Expr *best = srRun(ds, ops, nbOps, params);
    double cpu = (double)(clock() - start) / CLOCKS_PER_SEC;

    printf("\nBest expression found (%.2f s):\n%s = ", cpu, dsOutputName(ds));
    exprPrint(best, stdout);
    printf("\nMSE = %g\n", srMSE(best, ds));

    exprFree(best);
    dsFree(ds);
    opFree();
    return 0;
}
