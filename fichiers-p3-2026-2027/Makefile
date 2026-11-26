CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -O2
LDLIBS = -lm

COMMON = Expr.o Operators.o Dict.o Random.o

all: symreg

symreg: main.o SymbolicRegression.o Dataset.o List.o $(COMMON)
	$(CC) -o $@ $^ $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o symreg testExpr

.PHONY: all clean

main.o: main.c Dataset.h Expr.h SymbolicRegression.h Dict.h Operators.h
SymbolicRegression.o: SymbolicRegression.c SymbolicRegression.h Expr.h Dataset.h Random.h Operators.h
Dataset.o: Dataset.c Dataset.h Dict.h List.h
Expr.o: Expr.c Expr.h Operators.h Dict.h Random.h
Operators.o: Operators.c Operators.h
Dict.o: Dict.c Dict.h
List.o: List.c List.h
Random.o: Random.c Random.h