#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "Operators.h"
#include "Dict.h"


typedef struct {
    int arity;
    double (*func)(double, double);
} Operator;

static Dict *op = NULL;

static void terminate(const char *message)
{
    fprintf(stderr, "%s\n", message);
    exit(EXIT_FAILURE);
}


static double addition(double a, double b){
    return a + b;
}

static double soustraction(double a, double b){
    return a - b;
}

static double multiplication(double a, double b){
    return a * b;
}

static double division(double a, double b){
    if(b==0){
        return 1;
    }
    return a / b;
}

static double racine(double a, double b){
    (void)b;
    if (a<0){
        return sqrt(-a);
    }
    return sqrt(a);
}

static double sinus(double a, double b){
    (void)b;
    return sin(a);
}

static double cosinus(double a, double b){
    (void)b;
    return cos(a);
}

static double expon(double a, double b){
    (void)b;
    if (a>50){
        a=50;
    }
    return exp(a);
}


void opInit(){
    op=dictCreate(8);
    opRegister("sqrt",1,racine);
    opRegister("exp",1,expon);
    opRegister("+",2,addition);
    opRegister("-",2,soustraction);
    opRegister("*",2,multiplication);
    opRegister("/",2,division);
    opRegister("sin",1,sinus);
    opRegister("cos",1,cosinus);
}

void opFree(){
    dictFreeAll(op, free);
    op = NULL;
}

int opExists(const char *name){
    return dictContains(op,name);
}

int opArity(const char *name){
    Operator *o =dictSearch(op,name);
    return o->arity;
}

double opApply(const char *name, double a, double b){
    Operator *o =dictSearch(op,name);
    return o->func(a,b);
}

void opRegister(const char *name, int arity, double (*eval)(double, double)){
    Operator *operation = dictSearch(op, name);
    if (operation != NULL) {
        operation->arity = arity;
        operation->func = eval;
        return;
    }

    operation = malloc(sizeof(Operator));
    if (operation == NULL)
        terminate("Operator cannot be created due to malloc error");
    operation->arity = arity;
    operation->func  = eval;
    dictInsert(op, name, operation);
}

