/* llistav.h */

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

#ifndef LLISTAV_INCLUDED
#define LLISTAV_INCLUDED

#include "boolean.h"
#include "vertexs.h"
#include "triangles.h"

struct NodeLV {
    cdtVertex2D v;
    cdtTriangle vei;
    struct NodeLV *seg;
};

struct NodeLlistaV {
    struct NodeLV *ini;
    struct NodeLV *fi;
    cdtTriangle vei;
};

typedef struct NodeLlistaV *LlistaV;
typedef struct NodeLV *ElemLV;

LlistaV LlistaVBuida(cdtTriangle);
void AfegirDavantLlistaV(LlistaV, cdtVertex2D, cdtTriangle);
void AfegirDarreraLlistaV(LlistaV, cdtVertex2D, cdtTriangle);
void PosaTriangleBuitLV(ElemLV);
void TreureLlistaV(LlistaV, ElemLV); 
ElemLV PrimerElemLV(LlistaV);
ElemLV SeguentElemLV(ElemLV);
cdtBoolean DarrerElemLV(ElemLV);
cdtVertex2D VertexElemLV(ElemLV);
cdtTriangle TriangleElemLV(ElemLV);
cdtTriangle PrimerTriangleLV(LlistaV);
void DestruirLlistaV(LlistaV);

#endif /* LLISTAV_INCLUDED */
