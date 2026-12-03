/** poligon.c **/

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

/******************************************************************

    TAD Poligon : representacio de cares 2D
                  amb forats interiors
                  i punts que la limiten

*******************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include "boolean.h"
#include "assertp.h"
#include "poligon.h"


/***********************************/
/****** Funcions de creacio ********/
/***********************************/


cdtPolygon
cdtCreatePolygon(void) {
  cdtPolygon tmp;
  
  /* Busquem memoria lliure */
  
  tmp = (cdtPolygon) malloc( sizeof (struct cdtPolNode));
  assertp( tmp != (cdtPolygon)NULL, "Falta memoria");
  
  /* Omplim els valors dels camps per defecte */
  tmp->narest = 0;
  tmp->llistavtxs = Llista2DBuida();
  tmp->seg_forat = (cdtPolygon)NULL;
  tmp->cara = (cdtFace)NULL;
  
  return tmp;
}

cdtFace
cdtCreateFace(void) {
  cdtFace tmp;
  
  /* Busquem memoria lliure */
  
  tmp = (cdtFace) malloc( sizeof (struct cdtFaceNode));
  assertp( tmp != (cdtFace)NULL, "Falta memoria");
  
  /* Omplim els valors dels camps per defecte */
  tmp->nforats = 0;
  tmp->pol_ext = (cdtPolygon)NULL;
  tmp->forat_ini = (cdtPolygon)NULL;
  
  return tmp;
}

void
cdtAddVertexPolygon(cdtPolygon p, cdtVertex2D v) {
  AfegirFinalLlista(p->llistavtxs, (void *)v);
  p->narest++;
}

void
cdtSetExteriorPolygon(cdtFace c, cdtPolygon p) {
  
  assertp( c->pol_ext == (cdtPolygon)NULL, "La cara ja te poligon exterior");
  
  p->cara = c;
  c->pol_ext = p;
}

void
AfegirForatCara(cdtFace c, cdtPolygon f) {
  
  f->cara = c;
  f->seg_forat = c->forat_ini;
  c->forat_ini = f; 
  c->nforats++;
}

/***********************************/
/******* Funcions de consulta ******/
/***********************************/

int
NumeroVertexsPoligon(cdtPolygon p) {
  return p->narest;
}

cdtVertexPol
PrimerVertexPoligon(cdtPolygon p) {
  return (cdtVertexPol)PrimerElemLlista(p->llistavtxs);
}

cdtVertexPol
SeguentVertexPoligon(cdtVertexPol vtx) {
  return (cdtVertexPol)SeguentElemLlista(((ElemL) vtx));
}

cdtBoolean
DarrerVertexPoligon(cdtVertexPol vtx) {
  return ElemBuitLlista((ElemL)vtx);
}

cdtPolygon
SeguentForatCara(cdtPolygon p) {
  return p->seg_forat;
}

cdtBoolean
DarrerForatCara(cdtPolygon p){
  return p == (cdtPolygon)NULL;
}

cdtFace
CaraPoligon(cdtPolygon p) {
  return p->cara;
}

int
NumeroForatsCara(cdtFace c) {
  return c->nforats;
}

cdtPolygon
PoligonExteriorCara(cdtFace c) {
  return c->pol_ext;
}

cdtPolygon
PrimerForatCara(cdtFace c) {
  return c->forat_ini;
}

/***********************************/
/***** Funcions de destruccio ******/
/***********************************/

static void
DestruirPoligon(cdtPolygon p) 
{
  cdtVertexPol v, sv;
  
  if (p != (cdtPolygon) NULL) {
    
    v = PrimerVertexPoligon(p);
    while ( !DarrerVertexPoligon(v) ) {
      sv = SeguentVertexPoligon(v);
      free(v);
      v = sv;
    }
    free(p->llistavtxs);
  }
  
  free(p);
}

void
cdtDeleteFace(cdtFace c)
{
  cdtPolygon f, sf;
  
  if (c != (cdtFace)NULL) {
    
    DestruirPoligon(PoligonExteriorCara(c));
    
    f = PrimerForatCara(c);
    while( !DarrerForatCara(f) ) {
      sf = SeguentForatCara(f);
      DestruirPoligon(f);
      f = sf;
    }  
  }
  
  free(c);
}

void
CapsaContenidoraCara(cdtFace c, float *xmin, float *xmax, float *ymin, 
                     float *ymax)
{
  cdtVertexPol v;
  float x, y;
  
  v = PrimerVertexPoligon(PoligonExteriorCara(c));
  
  *xmin = *xmax = VertexPolU(v);
  *ymin = *ymax = VertexPolV(v);
  
  do {
    x = VertexPolU(v);
    y = VertexPolV(v);
    if (x>*xmax) *xmax = x;
    if (y>*ymax) *ymax = y;
    if (x<*xmin) *xmin = x;
    if (y<*ymin) *ymin = y;
    v = SeguentVertexPoligon(v);
  } while (!DarrerVertexPoligon(v));
  
  return;
}

/**EOF poligon.c**/
