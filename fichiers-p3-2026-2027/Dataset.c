#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Dataset.h"
#include "List.h"

#define MAX_LINE 10000
#define SEPARATORS " ,;\t\r\n"

struct Dataset_t
{
    int nbInputs;
    char **names; // the input names then the output name
    int nbSamples;
    double **values; // values[i]: the inputs then the output of sample i
    double *current; // the inputs of the sample selected by dsInputs
    Dict *inputs;    // input name -> pointer into current
};

static void terminate(const char *m)
{
    fprintf(stderr, "%s\n", m);
    exit(EXIT_FAILURE);
}

static char *copyString(const char *s)
{
    char *c = malloc(strlen(s) + 1);
    if (!c)
        terminate("Dataset: allocation error");
    strcpy(c, s);
    return c;
}

Dataset *dsLoad(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        fprintf(stderr, "Can not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    Dataset *ds = malloc(sizeof(Dataset));
    if (!ds)
        terminate("Dataset: allocation error");

    // First line: the variable names, stored in a list since their number is
    // not known in advance
    char line[MAX_LINE];
    if (!fgets(line, MAX_LINE, fp))
        terminate("Dataset: empty file");
    List *names = listCreate();
    for (char *tk = strtok(line, SEPARATORS); tk; tk = strtok(NULL, SEPARATORS))
        listInsertLast(names, copyString(tk));
    int nbCols = listSize(names);
    if (nbCols < 2)
        terminate("Dataset: there must be at least one input and one output");
    ds->nbInputs = nbCols - 1;
    ds->names = malloc(nbCols * sizeof(char *));
    if (!ds->names)
        terminate("Dataset: allocation error");
    int j = 0;
    for (ListNode *n = listHead(names); n; n = listNext(n))
        ds->names[j++] = listGetData(n);
    listFree(names);

    // Other lines: the samples, each one being an array of nbCols values,
    // stored in a list since their number is not known in advance
    List *rows = listCreate();
    int lineNb = 1;
    while (fgets(line, MAX_LINE, fp))
    {
        lineNb++;
        char *tk = strtok(line, SEPARATORS);
        if (!tk)
            continue; // empty line
        double *values = malloc(nbCols * sizeof(double));
        if (!values)
            terminate("Dataset: allocation error");
        for (j = 0; j < nbCols; j++, tk = strtok(NULL, SEPARATORS))
        {
            char *end;
            if (!tk || (values[j] = strtod(tk, &end), *end != '\0'))
            {
                fprintf(stderr, "%s, line %d: wrong format\n", filename, lineNb);
                exit(EXIT_FAILURE);
            }
        }
        listInsertLast(rows, values);
    }
    fclose(fp);

    ds->nbSamples = listSize(rows);
    ds->values = malloc(ds->nbSamples * sizeof(double *));
    if (!ds->values)
        terminate("Dataset: allocation error");
    int i = 0;
    for (ListNode *n = listHead(rows); n; n = listNext(n))
        ds->values[i++] = listGetData(n);
    listFree(rows);

    // A single dictionary, shared by all samples: name j -> &current[j]
    ds->current = calloc(ds->nbInputs, sizeof(double));
    if (!ds->current)
        terminate("Dataset: allocation error");
    ds->inputs = dictCreate(2 * ds->nbInputs + 1);
    for (j = 0; j < ds->nbInputs; j++)
        dictInsert(ds->inputs, ds->names[j], &ds->current[j]);
    return ds;
}

void dsFree(Dataset *ds)
{
    for (int i = 0; i < ds->nbSamples; i++)
        free(ds->values[i]);
    free(ds->values);
    free(ds->current);
    dictFree(ds->inputs);
    for (int j = 0; j <= ds->nbInputs; j++)
        free(ds->names[j]);
    free(ds->names);
    free(ds);
}

int dsNbSamples(Dataset *ds)
{
    return ds->nbSamples;
}

int dsNbInputs(Dataset *ds)
{
    return ds->nbInputs;
}

char **dsInputNames(Dataset *ds)
{
    return ds->names;
}

char *dsOutputName(Dataset *ds)
{
    return ds->names[ds->nbInputs];
}

Dict *dsInputs(Dataset *ds, int i)
{
    for (int j = 0; j < ds->nbInputs; j++)
        ds->current[j] = ds->values[i][j];
    return ds->inputs;
}

double dsOutput(Dataset *ds, int i)
{
    return ds->values[i][ds->nbInputs];
}
