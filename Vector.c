#include "Vector.h"

static bool ampliarVector(Vector* v);

bool vectorCrear(Vector* v, size_t tamElem)
{
    v->ce = 0;
    v->cap = 0;
    v->tamElem= 0;
    v->vec = malloc(CAP_INI*tamElem);
    if(!v->vec){
        return false;
    }
    v->tamElem= tamElem;
    v->cap = CAP_INI;
    return true;
}

void vectorDestruir(Vector* v){
    free(v->vec);
    v->vec = NULL;
    v->ce = 0;
    v->cap = 0;
}

int vectorInsertar(Vector* v, void * elem, int pos){
    if(pos<0||pos>v->ce){
        return 0;
    }
    if(v->ce==v->cap){
        if(!ampliarVector(v)){
            return SIN_MEM;
        }
    }
    void* ult = v->vec+(v->ce-1)*v->tamElem;
    void* dirIns= v->vec + pos*v->tamElem;
    for(void *j =ult;j>=dirIns;j-=v->tamElem){
        memmove(j+v->tamElem,j,v->tamElem);
    }
    memcpy(dirIns,elem,v->tamElem);
    v->ce++;
    return TODO_OK;
}

bool ampliarVector(Vector* v){
    size_t nCap = v->cap * FACTOR_INCR;
    void* vecaux = realloc(v->vec,nCap*v->tamElem);
    if(!vecaux){
        return false;
    }
    printf("Ampliacion del vector de %zu a %zu.\n", v->cap, nCap);
    v->vec = vecaux;
    v->cap = nCap;
    return true;
}

void vectorVaciar(Vector* v){
    v->ce = 0;
    v->cap = CAP_INI;
    v->vec = realloc(v->vec,v->cap*sizeof(int));
}

// Devuelve un puntero genérico al elemento en la posición dada
void* vectorObtenerElem(const Vector* v, size_t pos) {
    if (pos >= v->ce) {
        return NULL;
    }
    return (char*)v->vec + (pos * v->tamElem);
}

size_t vectorSize(const Vector* v) {
    return v->ce;
}

bool vectorIntercambiar(Vector* v, size_t pos1, size_t pos2) {
    if (pos1 >= v->ce || pos2 >= v->ce) {
        return false;
    }
    if (pos1 == pos2) {
        return true;
    }

    void* temp = malloc(v->tamElem);
    if (!temp) {
        return false;
    }

    void* dir1 = v->vec + (pos1 * v->tamElem);
    void* dir2 = v->vec + (pos2 * v->tamElem);

    memcpy(temp, dir1, v->tamElem);
    memcpy(dir1, dir2, v->tamElem);
    memcpy(dir2, temp, v->tamElem);

    free(temp);

    return true;
}
