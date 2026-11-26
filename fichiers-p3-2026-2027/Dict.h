#ifndef DICT_H
#define DICT_H

typedef struct Dict_t Dict;

// create dictionary
Dict *dictCreate(int m);

// free dictionary (including all keys but not the values)
void dictFree(Dict *d);

// free dictionary (including all keys) and call freeValue on each value
// (freeValue may be NULL, in which case dictFreeAll is equivalent to dictFree)
void dictFreeAll(Dict *d, void (*freeValue)(void *));

// search key in dictionary
void *dictSearch(Dict *d, const char *key);

// Check if key is in dictionary
int dictContains(Dict *d, const char *key);

// insert value in dictionary key (a copy of the key is created)
void dictInsert(Dict *d, const char *key, void *value);

#endif
