#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "Operators.h"
#include "Dict.h"

void opInit(){
    const Dict *op=dictCreate(8);
    dictInsert(op,"rac",sqrt);
    dictInsert(op,"exp",exp);
    dictInsert(op,"");
    dictInsert(op,);
    dictInsert(op,);
    dictInsert(op,);
    dictInsert(op,);
    dictInsert(op,);
}

void opFree(){
    dictFree(op);
}

void opExists(const char *name){

}

int opParity(const char *name){

}

double opApply(const char *name, double a, double b){

}

void opRegister(const char *name, int arity, double (*eval)(double, double)){

}
