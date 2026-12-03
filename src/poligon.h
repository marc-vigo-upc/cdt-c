/* poligon.h */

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

#ifndef POLIGON_INCLUDED
#define POLIGON_INCLUDED

#include "llistespts.h"

struct cdtPolNode;
struct cdtFaceNode;

struct cdtPolNode {
     int narest;
     Llista2D llistavtxs;
     struct cdtPolNode *seg_forat;
     struct cdtFaceNode *cara;
};

struct cdtFaceNode {
     int nforats;
     struct cdtPolNode *pol_ext;
     struct cdtPolNode *forat_ini;
};

/*** Tipus Publics ***/

typedef ElemL cdtVertexPol;
typedef struct cdtPolNode  *cdtPolygon;
typedef struct cdtFaceNode *cdtFace;

/*** Funcions Publiques ***/

cdtPolygon cdtCreatePolygon(void);
cdtFace cdtCreateFace(void);

void cdtAddVertexPolygon(cdtPolygon, cdtVertex2D);
void cdtSetExteriorPolygon(cdtFace, cdtPolygon);
void AfegirForatCara(cdtFace, cdtPolygon);

int NumeroVertexsPoligon(cdtPolygon);
cdtVertexPol PrimerVertexPoligon(cdtPolygon);
cdtVertexPol SeguentVertexPoligon(cdtVertexPol);
cdtBoolean DarrerVertexPoligon(cdtVertexPol);
cdtPolygon SeguentForatCara(cdtPolygon);
cdtBoolean DarrerForatCara(cdtPolygon);
cdtFace CaraPoligon(cdtPolygon);
int NumeroForatsCara(cdtFace);
cdtPolygon PoligonExteriorCara(cdtFace);
cdtPolygon PrimerForatCara(cdtFace);

#define GetVertexPol(vp) ((cdtVertex2D)ApuntadorElemLlista(vp))
#define VertexPolU(vp) VertexU(GetVertexPol(vp))
#define VertexPolV(vp) VertexV(GetVertexPol(vp))

void CapsaContenidoraCara(cdtFace c, float *, float *, float *, float *);

void cdtDeleteFace(cdtFace);

#endif /* POLIGON_INCLUDED */
