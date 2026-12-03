/* pila.c */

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

#include <stdio.h>
#include <stdlib.h>
#include "boolean.h"
#include "assertp.h"
#include "poligon.h"
#include "triangles.h"
#include "pila.h"


Pila PilaBuida(void)
{
    return (Pila)NULL;
}


cdtBoolean
EsBuida(Pila p) 
{
    return p==(Pila)NULL;
}


Pila Push(Pila p, cdtTriangle t1) 
{
    Pila tmp;

    tmp = (Pila) malloc( sizeof (struct NodePila));
    assertp( tmp != (Pila)NULL, "Falta Memoria");

    tmp->t = t1;
    tmp->seg = p;
    p = tmp;

    return p;
}


cdtTriangle Top(Pila p)
{
    assertp( p != (Pila)NULL, "Pila buida");

    return p->t;
}


Pila Pop(Pila p) 
{
    Pila p2;

    assertp (p != (Pila)NULL, "Pila buida");

    p2 = p;
    p = p->seg;
    free(p2);

    return p;
}
