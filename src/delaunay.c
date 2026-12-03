/* delaunay.c */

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
#include <math.h>
#include "boolean.h"
#include "assertp.h"
#include "poligon.h"
#include "triangles.h"
#include "pila.h"
#include "llistav.h"
#include "delaunay.h"

#define MONxi -0.01      /**  Coords de mon. normalitzades **/
#define MONxf  1.01
#define MONyi -0.01
#define MONyf  1.01


static cdtVertex2D SuperVertex1, SuperVertex2, SuperVertex3;  /** Per simplificar **/


static cdtBoolean 
VertexsIguals(cdtVertex2D v1, cdtVertex2D v2)
{
  return VertexU(v1)==VertexU(v2) && VertexV(v1)==VertexV(v2);
}


static void
NormalitzaCoordenadesCara(cdtFace c, float xmin, float xmax, float ymin,
                          float ymax)
{
  cdtPolygon    p;
  cdtVertexPol  v;
  float      x, y;
  
  xmax = xmax - xmin;
  ymax = ymax - ymin;
  
  if (ymax>xmax) xmax = ymax;
  else ymax = xmax;
  
  p = PrimerForatCara(c);
  while (!DarrerForatCara(p)){
    v = PrimerVertexPoligon(p);
    do {
      x = (VertexPolU(v)-xmin)/xmax;
      y = (VertexPolV(v)-ymin)/ymax;
      ModifCoordsVertex2D(GetVertexPol(v), x, y);
      v = SeguentVertexPoligon(v);
    } while(!DarrerVertexPoligon(v));
    p = SeguentForatCara(p);
  }
  
  /* Afegim els vertexs del poligon exterior de la cara */
  
  v = PrimerVertexPoligon(PoligonExteriorCara(c));
  do {
    x = (VertexPolU(v)-xmin)/xmax;
    y = (VertexPolV(v)-ymin)/ymax;
    ModifCoordsVertex2D(GetVertexPol(v), x, y);
    v = SeguentVertexPoligon(v);
  } while(!DarrerVertexPoligon(v));
}

static void
NormalitzaCoordenadesLlista(Llista2D ll, float xmin, float xmax, 
                            float ymin, float ymax)
{
  ElemL      e;
  cdtVertex2D   vtx;
  float      x, y;
  
  xmax = xmax - xmin;
  ymax = ymax - ymin;
  
  if (ymax>xmax) xmax = ymax;
  else ymax = xmax;
  
  e = PrimerElemLlista(ll);
  while (!ElemBuitLlista(e)){
    vtx = LLVertex2DElemL(e);
    x = (VertexU(vtx)-xmin)/xmax;
    y = (VertexV(vtx)-ymin)/ymax;
    ModifCoordsVertex2D(vtx, x, y);
    e = SeguentElemLlista(e);
  }
}

static void
RestitueixCoordenadesCara(cdtFace c, float xmin, float xmax, float ymin,
                          float ymax)
{
  cdtPolygon    p;
  cdtVertexPol  v;
  float      x, y;
  
  xmax = xmax - xmin;
  ymax = ymax - ymin;
  
  if (ymax>xmax) xmax = ymax;
  else ymax = xmax;
  
  p = PrimerForatCara(c);
  while (!DarrerForatCara(p)){
    v = PrimerVertexPoligon(p);
    do {
      x = VertexPolU(v)*xmax+xmin;
      y = VertexPolV(v)*ymax+ymin;
      ModifCoordsVertex2D(GetVertexPol(v), x, y);
      v = SeguentVertexPoligon(v);
    } while(!DarrerVertexPoligon(v));
    p = SeguentForatCara(p);
  }
  
  /* Afegim els vertexs del poligon exterior de la cara */
  
  v = PrimerVertexPoligon(PoligonExteriorCara(c));
  do {
    x = VertexPolU(v)*xmax+xmin;
    y = VertexPolV(v)*ymax+ymin;
    ModifCoordsVertex2D(GetVertexPol(v), x, y);
    v = SeguentVertexPoligon(v);
  } while(!DarrerVertexPoligon(v));
}

static void
RestitueixCoordenadesLlista(Llista2D ll, float xmin, float xmax, 
                            float ymin, float ymax)
{
  ElemL      e;
  cdtVertex2D   vtx;
  float      x, y;
  
  xmax = xmax - xmin;
  ymax = ymax - ymin;
  
  if (ymax>xmax) xmax = ymax;
  else ymax = xmax;
  
  e = PrimerElemLlista(ll);
  while (!ElemBuitLlista(e)){
    vtx = LLVertex2DElemL(e);
    x = VertexU(vtx)*xmax+xmin;
    y = VertexV(vtx)*ymax+ymin;
    ModifCoordsVertex2D(vtx, x, y);
    e = SeguentElemLlista(e);
  }
}

static cdtBoolean
PuntDinsCircumcercle(cdtTriangle t, int i, cdtVertex2D v,
                     RutCC Circumcercle, void *userData)
{
  /* Generalitzacio de la distancia, es a dir, del criteri que 
     decideix quin si un punt esta dins del circumcercle d'un triangle */
  
  cdtVertex2D v1, v2, v3;
  
  v3 = VertexTriangle(t,i);
  i = (i+1)%3;
  v2 = VertexTriangle(t,i);
  i = (i+1)%3;
  v1 = VertexTriangle(t,i);
  
  return (*Circumcercle)(v1, v2, v3, v, userData);
}

cdtBoolean
cdtAddPointDelaunayTriangulation(cdtTriangulation TT, cdtVertex2D v,
                                 RutCC Circumcercle,
                                 void *userData)
{
  Pila pila;
  cdtTriangle t, t1, t2, t3, topo;
  int i;
  
  pila = PilaBuida();
  
  t1 = LocalitzaPunt(TT, v);
  
  if (VertexsIguals(v, VertexTriangle(t1, 0)) || 
      VertexsIguals(v, VertexTriangle(t1, 1)) ||
      VertexsIguals(v, VertexTriangle(t1, 2)) ) {
    warning(False, "Vertex ja existent a la triangulacio"/*, 1*/);
    return False;
  }
  
  DividirTriangle(TT, t1, &t2, &t3, v);
  
  if (!TriangleBuit(TriangleOposat(t1, v))) pila = Push(pila, t1);
  if (!TriangleBuit(TriangleOposat(t2, v))) pila = Push(pila, t2);
  if (!TriangleBuit(TriangleOposat(t3, v))) pila = Push(pila, t3);
  
  while (!EsBuida(pila)) {
    
    t = Top(pila);	
    pila = Pop(pila);
    topo = TriangleOposat(t, v);
    i = VertexOposat(topo, t);
    
    if (!ArestaFixa(t, topo) && 
        PuntDinsCircumcercle(topo, i, v, Circumcercle, userData )) {
      
      IntercanviaAresta(t, topo);
      
      if (!TriangleBuit(TriangleOposat(t, v))) 
        pila = Push(pila, t);
      if (!TriangleBuit(TriangleOposat(topo, v))) 
        pila = Push(pila, topo);
    }
  }
  
  return True;
}

static void
ReferVeinatgesInteriors(LlistaV L)
{
  ElemLV e1, e2;
  cdtTriangle t1, t2;
  cdtVertex2D v1, v2;
  cdtBoolean trobat;
  int i;
  
  e1 = PrimerElemLV(L);
  while (!DarrerElemLV(e1)) {
    t1 = TriangleElemLV(e1);
    v1 = VertexElemLV(e1);
    
    /* El triangle vei de t respecte a l'aresta v1-v2 sera el null */
    for (i=0; (i<3) && v1!=VertexTriangle(t1, i); i++);
    assertp(i<3, "Vertex no pertanyent al triangle");
    v2 = VertexTriangle(t1, (i+1)%3);
    
    /* Busquem la parella dins la llista de triangles */
    e2 = e1;
    trobat = False;
    while (!trobat) {
      e2 = SeguentElemLV(e2);
      assertp(!DarrerElemLV(e2), "Llista mal formada");
      if (v2 == VertexElemLV(e2)) {
        t2 = TriangleElemLV(e2);
        for (i=0; (i<3) && v2!=VertexTriangle(t2, i); i++);
        assertp(i<3, "Vertex no pertanyent al triangle");
        trobat = VertexTriangle(t2, (i+1)%3)==v1;
      }
    }
    
    /* Actualitzem la relacio de veinatge */
    ModifVeins(t1, t2, v1, v2);
    
    /* Eliminem els dos elements de la llista */
    TreureLlistaV(L, e1);
    TreureLlistaV(L, e2);
    
    e1 = PrimerElemLV(L);
  }
}

static void
ActualitzaLlistaNuls(LlistaV L, cdtTriangle t) 
{
  ElemLV e;
  
  e = PrimerElemLV(L);
  while (!DarrerElemLV(e)) {
    if (TriangleElemLV(e)==t) PosaTriangleBuitLV(e);
    e = SeguentElemLV(e);
  }
}

static cdtTriangle
TriangularDelaunayPoligonArestaVisible(cdtTriangulation TT, cdtVertex2D v1, 
                                       LlistaV L, cdtVertex2D v3, 
                                       LlistaV Lbuids,
                                       RutCC Circumcercle,
                                       void *userData) 
{
  cdtVertex2D v, v2;
  ElemLV e;
  LlistaV Ldre, Lesq;
  cdtTriangle t, t1, t2;
  
  e = PrimerElemLV(L);
  
  if (DarrerElemLV(e))  {          /* Llista buida */
    return PrimerTriangleLV(L);
  }
  
  v2 = VertexElemLV(e);
  e = SeguentElemLV(e);
  
  t = CreaTriangle(v1, v3, v2);
  
  while (!DarrerElemLV(e)) {
    v = VertexElemLV(e);
    if (VertexPerSobreAresta(v, v1, v2) 
        && (VertexPerSobreAresta(v, v2, v3) ||
            PuntDinsCircumcercle(t, 0, v, Circumcercle, userData)) ) {
      /* Aquest punt es millor */
      v2 = v;
      ModifVertexTriangle(t, 2, v);
    }
    e = SeguentElemLV(e);
  }
  
  /* Formem les subllistes esquerra i dreta */
  
  Lesq = LlistaVBuida(PrimerTriangleLV(L));
  e = PrimerElemLV(L);
  while (VertexElemLV(e) != v2) {
    AfegirDarreraLlistaV(Lesq, VertexElemLV(e), TriangleElemLV(e));
    e = SeguentElemLV(e);
  }
  
  Ldre = LlistaVBuida(TriangleElemLV(e));
  e = SeguentElemLV(e);
  while (!DarrerElemLV(e)) {
    AfegirDarreraLlistaV(Ldre, VertexElemLV(e), TriangleElemLV(e));
    e = SeguentElemLV(e);
  }
  
  AfegirTriangle(TT, t);
  
  t1 = TriangularDelaunayPoligonArestaVisible(TT, v1, Lesq, v2, Lbuids,
                                              Circumcercle, userData);
  t2 = TriangularDelaunayPoligonArestaVisible(TT, v2, Ldre, v3, Lbuids,
                                              Circumcercle, userData);
  
  if (TriangleBuit(t1)) {
    AfegirDarreraLlistaV(Lbuids, v2, t);
  }
  else {
    ModifVeins(t, t1, v1, v2);
    if (ArestaFixa(t1, t))  FixaAresta(t, t1);    
  }
  
  if (TriangleBuit(t2)) {
    AfegirDarreraLlistaV(Lbuids, v3, t);
  }
  else {
    ModifVeins(t, t2, v2, v3);
    if (ArestaFixa(t2, t))  FixaAresta(t, t2);
  }
  
  DestruirLlistaV(Ldre);
  DestruirLlistaV(Lesq);
  
  return t;
}

void
cdtAddEdgeDelaunayTriangulation(cdtTriangulation TT, cdtVertex2D v1, 
                                cdtVertex2D v2, RutCC Circumcercle,
                                void *userData)
{
  int i;
  LlistaV Lsup, Linf, Lbuids;
  cdtTriangle t1, t2, t, tseg;
  cdtVertex2D vant, vsup, vinf, vopo;
  
  t = LocalitzaPunt(TT, v1);
  t = TrobaDireccioAresta(t, v1, v2);
  
  /* Busquem els vertexs compartits per t i tseg */
  vsup = VertexTriangle(t, 0);
  vinf = VertexTriangle(t, 1);
  if (vsup == v1) vsup = VertexTriangle(t, 2);
  if (vinf == v1) vinf = VertexTriangle(t, 2);
  
  /* Si v2 es de t, no caldra que farem res mes que marcar l'aresta  
     ja existent */
  if (vsup == v2 || vinf == v2) {
    i=0;
    while (VertexTriangle(t, i) != v1) i++;
    if (VertexTriangle(t, (i+1)%3)==v2) {
      t2 = TriangleVei(t, i);
    } else {
      t2 = TriangleVei(t, (i+2)%3);
    }
    FixaAresta(t, t2);
    
    return;
  }
  
  if (VertexPerSobreAresta(vinf, v1, v2)) {
    /* Intercanviem els vertexs superior i inferior */
    vopo = vinf;
    vinf = vsup;
    vsup = vopo;
  }
  
  Lsup = LlistaVBuida(TriangleOposat(t, vinf));
  Linf = LlistaVBuida(TriangleOposat(t, vsup));
  
  vant = v1;
  tseg = TriangleOposat(t, v1);
  
  while(v2!=vsup && v2!=vinf) {
    i = VertexOposat(tseg, t);
    vopo = VertexTriangle(tseg, i);
    if (VertexPerSobreAresta(vopo, v1, v2)) {
      AfegirDavantLlistaV(Lsup, vsup, TriangleOposat(tseg, vinf));
      vant = vsup;
      vsup = vopo;
    } else {
      AfegirDarreraLlistaV(Linf, vinf, TriangleOposat(tseg, vsup));
      vant = vinf;
      vinf = vopo;
    }
    
    ActualitzaLlistaNuls(Lsup, t);
    ActualitzaLlistaNuls(Linf, t);
    TreureTriangle(TT, t);
    t = tseg;
    tseg = TriangleOposat(t, vant);
  }
  
  if (v2==vsup) {
    AfegirDarreraLlistaV(Linf, vinf, tseg);
  } else {
    AfegirDavantLlistaV(Lsup, vsup, tseg);
  }
  
  ActualitzaLlistaNuls(Linf, t);
  ActualitzaLlistaNuls(Lsup, t);
  TreureTriangle(TT, t);
  
  Lbuids = LlistaVBuida((cdtTriangle)NULL );
  t1 = TriangularDelaunayPoligonArestaVisible(TT, v2, Lsup, v1, Lbuids,
                                              Circumcercle, userData);
  t2 = TriangularDelaunayPoligonArestaVisible(TT, v1, Linf, v2, Lbuids,
                                              Circumcercle, userData);
  
  ReferVeinatgesInteriors(Lbuids);
  DestruirLlistaV(Lbuids);
  
  ModifVeins(t1, t2, v1, v2);
  FixaAresta(t1, t2);
  
  DestruirLlistaV(Lsup);
  DestruirLlistaV(Linf);
  
}

static void
MarcaTrianglesRec(cdtTriangle t, cdtBoolean m)
{
  int i;
  cdtTriangle vei;
  
  PosaMarcaTriangle(t, m);
  
  for (i=0; i<3; i++) {
    vei = TriangleVei(t, i);
    if (!TriangleBuit(vei) && MarcaTriangle(vei) < 0) {
      if (ArestaFixa(t, vei))
        MarcaTrianglesRec(vei, !m);
      else
        MarcaTrianglesRec(vei, m);
    }
  }
  return;
}

void
cdtDeleteExteriorTriangles(cdtTriangulation TT) { 
  
  /* Partim d'un triangle exterior, que destruirem.
     Per cada vei, si esta connectat per una aresta marcada
     no el destruim, altrament el guardem.
     Es segueix el proces recursivament (algorisme de germen).
     */
  
  cdtTriangle t, st;
  
  t = cdtFirstTriangle(TT);
  while (VertexU(VertexTriangle(t, 0))<10 && 
         VertexU(VertexTriangle(t, 1))<10 &&
         VertexU(VertexTriangle(t, 2))<10) {
    t = cdtNextTriangle(t);
  }
  
  MarcaTrianglesRec(t, True);
  
  t = cdtFirstTriangle(TT);
  while (!DarrerTriangle(t)) {
    st = cdtNextTriangle(t);
    if (MarcaTriangle(t)) TreureTriangle(TT, t);
    t = st;
  }
  
  DestruirVertex2D(SuperVertex1);
  DestruirVertex2D(SuperVertex2);
  DestruirVertex2D(SuperVertex3);
}


cdtTriangulation
cdtSuperTrianIni(void)
{
  SuperVertex1 = cdtCreateVertex2D(   1, 101);
  SuperVertex2 = cdtCreateVertex2D( 101,-101);
  SuperVertex3 = cdtCreateVertex2D(-101,-101);
  return IniTriangulacio(CreaTriangle(SuperVertex1, SuperVertex2, 
                                      SuperVertex3));
}

cdtTriangulation
cdtSuperDelaunayFace(cdtFace c, RutCC Circumcercle, void *userData)
{
  cdtVertexPol v, sv;
  cdtPolygon p;
  cdtTriangulation TT;
  cdtBoolean nouPunt = False;
  
  /* La triangulacio inicial conte nomes el supertriangle */
  
  SuperVertex1 = cdtCreateVertex2D(   1, 101);
  SuperVertex2 = cdtCreateVertex2D( 101,-101);
  SuperVertex3 = cdtCreateVertex2D(-101,-101);
  TT = IniTriangulacio(CreaTriangle(SuperVertex1, SuperVertex2, 
                                    SuperVertex3));
  
  /* Afegim els vertexs dels poligons interiors de la cara (forats) */
  
  p = PrimerForatCara(c);
  while (!DarrerForatCara(p)){
    sv = v = PrimerVertexPoligon(p);
    cdtAddPointDelaunayTriangulation(TT, GetVertexPol(v), Circumcercle,
                                     userData);
    do {
      sv = SeguentVertexPoligon(sv);
      if (!DarrerVertexPoligon(sv)) {
        nouPunt = cdtAddPointDelaunayTriangulation(TT, GetVertexPol(sv),
                                                   Circumcercle,
                                                   userData);
        if (nouPunt) {
          cdtAddEdgeDelaunayTriangulation(TT, GetVertexPol(v), 
                                          GetVertexPol(sv),
                                          Circumcercle,
                                          userData);
          v = sv;
        }
      }
    } while(!DarrerVertexPoligon(sv));
    sv = PrimerVertexPoligon(p);
    if (nouPunt) {
      cdtAddEdgeDelaunayTriangulation(TT, GetVertexPol(v),
                                      GetVertexPol(sv),
                                      Circumcercle, userData);
    }
    p = SeguentForatCara(p);
  }
  
  /* Afegim els vertexs del poligon exterior de la cara */
  
  sv = v = PrimerVertexPoligon(PoligonExteriorCara(c));
  cdtAddPointDelaunayTriangulation(TT, GetVertexPol(v), Circumcercle, 
                                   userData);
  do {
    sv = SeguentVertexPoligon(sv);
    if (!DarrerVertexPoligon(sv)) {
      nouPunt = cdtAddPointDelaunayTriangulation(TT, GetVertexPol(sv),
                                                 Circumcercle, userData);
      if (nouPunt) {
        cdtAddEdgeDelaunayTriangulation(TT, GetVertexPol(v), 
                                        GetVertexPol(sv), 
                                        Circumcercle, userData);
        v = sv;
      }
    }
  } while(!DarrerVertexPoligon(sv));
  sv = PrimerVertexPoligon(PoligonExteriorCara(c));
  if (nouPunt) {
    cdtAddEdgeDelaunayTriangulation(TT, GetVertexPol(v), 
                                    GetVertexPol(sv), Circumcercle,
                                    userData);
  }
  return TT;
}

cdtTriangulation
cdtDelaunayFace(cdtFace cara, RutCC Circumcercle, void *userData)
{
  cdtTriangulation TT;
  float xmin, xmax, ymin, ymax;
  
  CapsaContenidoraCara(cara, &xmin, &xmax, &ymin, &ymax);
  NormalitzaCoordenadesCara(cara, xmin, xmax, ymin, ymax);
  
  TT = cdtSuperDelaunayFace(cara, Circumcercle, userData);
  
  cdtDeleteExteriorTriangles(TT);
  
  RestitueixCoordenadesCara(cara, xmin, xmax, ymin, ymax);
  
  return TT;
}

cdtTriangulation
cdtDelaunayFaceInteriorVertices(cdtFace cara, Llista2D ptsInteriors,
                                RutCC Circumcercle, void *userData)
{
  cdtTriangulation TT;
  float xmin, xmax, ymin, ymax;
  ElemL e;
  
  CapsaContenidoraCara(cara, &xmin, &xmax, &ymin, &ymax);
  NormalitzaCoordenadesCara(cara, xmin, xmax, ymin, ymax);
  NormalitzaCoordenadesLlista(ptsInteriors, xmin, xmax, ymin, ymax);
  
  TT = cdtSuperDelaunayFace(cara, Circumcercle, userData);
  e = PrimerElemLlista(ptsInteriors);
  while (!ElemBuitLlista(e)) {
    cdtAddPointDelaunayTriangulation(TT, LLVertex2DElemL(e),
                                     Circumcercle, userData);
    e = SeguentElemLlista(e);
  }
  
  cdtDeleteExteriorTriangles(TT);
  
  RestitueixCoordenadesCara(cara, xmin, xmax, ymin, ymax);
  RestitueixCoordenadesLlista(ptsInteriors, xmin, xmax, ymin, ymax);
  
  return TT;
}

/**EOF**/
