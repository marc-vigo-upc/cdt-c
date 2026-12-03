/* llistav.c */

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
#include "llistav.h"


LlistaV LlistaVBuida(cdtTriangle t)
{
    LlistaV tmp;

    tmp = (LlistaV) malloc( sizeof (struct NodeLlistaV));
    assertp( tmp != (LlistaV)NULL, "Falta Memoria");

    tmp->vei = t;
    tmp->ini = tmp->fi = (ElemLV)NULL;
    
    return tmp;
}


void AfegirDavantLlistaV(LlistaV l, cdtVertex2D v, cdtTriangle t)
{
    ElemLV tmp;

    tmp = (ElemLV) malloc( sizeof (struct NodeLV));
    assertp( tmp != (ElemLV)NULL, "Falta Memoria");

    tmp->v = v;
    tmp->vei = l->vei;
    tmp->seg = l->ini;
    if (l->ini==(ElemLV)NULL) l->fi = tmp;
    l->ini = tmp;
    l->vei = t;
}


void AfegirDarreraLlistaV(LlistaV l, cdtVertex2D v, cdtTriangle t)
{
    ElemLV tmp;

    tmp = (ElemLV) malloc( sizeof (struct NodeLV));
    assertp( tmp != (ElemLV)NULL, "Falta Memoria");

    tmp->v = v;
    tmp->vei = t;
    tmp->seg = (ElemLV)NULL;
    if (l->fi==(ElemLV)NULL) l->ini = tmp;
                        else l->fi->seg = tmp;
    l->fi = tmp;
}


void TreureLlistaV(LlistaV l, ElemLV e) {
    ElemLV tmp, ant;
    
    ant = (ElemLV)NULL;
    tmp = l->ini;

    while (tmp != e) {
        ant = tmp;
        tmp = tmp->seg;
    }

    if (e == l->ini) 
        l->ini = e->seg;
    else 
        ant->seg = e->seg;

    if (e == l->fi)
        l->fi = ant;

    free(e);    
}


void PosaTriangleBuitLV(ElemLV e)
{
    e->vei = (cdtTriangle)NULL;
}


ElemLV PrimerElemLV(LlistaV l)
{
    return l->ini;
}


ElemLV SeguentElemLV(ElemLV e)
{
    return e->seg;
}


cdtBoolean
DarrerElemLV(ElemLV e)
{
    return e==(ElemLV)NULL;
}


cdtVertex2D VertexElemLV(ElemLV e)
{
    return e->v;
}

cdtTriangle TriangleElemLV(ElemLV e)
{
    return e->vei;
}

cdtTriangle PrimerTriangleLV(LlistaV l)
{
    return l->vei;
}


void DestruirLlistaV(LlistaV l)
{
    ElemLV e, es;

    e = l->ini;
    while (e!=(ElemLV)NULL) {
        es = e->seg;
        free(e);
        e = es;
    }

    free(l);
}
