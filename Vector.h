#ifndef VECTOR_H_INCLUDED
#define VECTOR_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define CAP_INI 24
#define SIN_MEM 1
#define TODO_OK 0
#define FACTOR_INCR 1.5
#define FACTOR_DECR 0.5
#define FACTOR_OCUPACION 0.5

typedef struct{
    void * vec;
    size_t ce;
    size_t cap;
    size_t tamElem;
}Vector;

bool vectorCrear(Vector* v, size_t tamElem);
void vectorDestruir(Vector* v);
int vectorInsertar(Vector* v, void * elem, int pos);
void vectorVaciar(Vector* v);
void* vectorObtenerElem(const Vector* v, size_t pos);
size_t vectorSize(const Vector* v);
bool vectorIntercambiar(Vector* v, size_t pos1, size_t pos2);

#endif // VECTOR_H_INCLUDED
