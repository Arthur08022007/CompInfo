#ifndef DATASET_H
#define DATASET_H

#include "Dict.h"

/* A dataset is a set of samples (input-output pairs). Each sample gives a
 * value to each input variable and to the output.
 *
 * File format: the first line contains the names of the input variables
 * followed by the name of the output, the other lines contain the values of
 * the inputs and of the output for one sample. Values are separated by
 * spaces, tabs or commas. Example with two inputs (x and y) and an output z:
 *
 *    x  y  z
 *    1  2  5
 *    0  1  1.5
 */

typedef struct Dataset_t Dataset;

/* Loads a dataset from a file. Exits with an error message if the file can
 * not be read or is not in the right format. */
Dataset *dsLoad(const char *filename);

/* Frees the dataset. */
void dsFree(Dataset *ds);

/* Returns the number of samples of the dataset. */
int dsNbSamples(Dataset *ds);

/* Returns the number of input variables. */
int dsNbInputs(Dataset *ds);

/* Returns the array of the names of the dsNbInputs(ds) input variables. */
char **dsInputNames(Dataset *ds);

/* Returns the name of the output. */
char *dsOutputName(Dataset *ds);

/* Returns the inputs of sample i (0 <= i < dsNbSamples(ds)), as a
 * dictionary associating to each input name a pointer to its value
 * (a double *). This dictionary can be given to exprEval.
 *
 * Warning: the same dictionary is returned for all samples, its values
 * being overwritten by those of sample i at each call. The returned
 * dictionary is thus only valid until the next call to dsInputs, and it must
 * not be modified nor freed by the caller. */
Dict *dsInputs(Dataset *ds, int i);

/* Returns the output of sample i (0 <= i < dsNbSamples(ds)). */
double dsOutput(Dataset *ds, int i);

#endif
