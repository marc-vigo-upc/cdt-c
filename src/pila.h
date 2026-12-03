/* pila.h */

/*
 * (C) Marc Vigo-Anglada
 *     An improved incremental algorithm for constructing restricted 
 *     delaunay triangulations
 *     Computers & Graphics, 21(2):215-223, March/April 1997
 *
 *     Seccio d'Informatica Grafica (Computer Graphics Section)
 *     Departament de Llenguatges i Sistemes Informatics
 *     Universitat Politecnica de Catalunya
 */

#ifndef PILA_INCLUDED
#define PILA_INCLUDED

#include "boolean.h"
#include "triangles.h"

struct NodePila {
    cdtTriangle t;
    struct NodePila *seg;
};

/*** Tipus Public ***/

typedef struct NodePila *Pila;

/*** Funcions Publiques del tipus ***/

Pila PilaBuida(void);
Pila Push(Pila, cdtTriangle);
Pila Pop(Pila);
cdtTriangle Top(Pila);
cdtBoolean EsBuida(Pila);

#endif /* PILA_INCLUDED */
