/* triangles.c */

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

/***************************************************************************

        TAD Triangle : Definicio de triangles 
                       i de triangulacions

 ***************************************************************************/


#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "boolean.h"
#include "assertp.h"
#include "triangles.h"

cdtTriangle
CreaTriangle(cdtVertex2D v0, cdtVertex2D v1, cdtVertex2D v2)
{
  cdtTriangle tmp;
  
  /* Busquem memoria lliure */
  
  tmp = (cdtTriangle) malloc ( sizeof (struct TrianNode));
  assertp( tmp != (cdtTriangle)NULL, "Falta memoria");
  
  /* inicialitzem valors */
  
  tmp->v[0] = v0;
  tmp->v[1] = v1;
  tmp->v[2] = v2;
  tmp->t[0] = tmp->t[1] = tmp->t[2] = (cdtTriangle)NULL;
  tmp->marca = -1;
  tmp->ar_fixa[0] = tmp->ar_fixa[1] = tmp->ar_fixa[2] = False;
  tmp->seg_trian = tmp->ant_trian = (cdtTriangle)NULL;
  
  return tmp;
}

void
ModifVeins(cdtTriangle t1, cdtTriangle t2, cdtVertex2D v1, cdtVertex2D v2)
{
  short i, ia;
  cdtVertex2D vaux;
  
  /* Busquem els vertexs que es corresponen */
  
  for (i=0; (i<3) && (t1->v[i]!=v1); i++);
  
  assertp( i!=3, "Triangles no veins");
  
  ia = (i+2) % 3;
  if (t1->v[ia]==v2) { 
    vaux = v1;
    v1 = v2;
    v2 = vaux;
    i = ia;
  }
  
  assertp( t1->v[(i+1)%3]==v2, "Triangles no veins");
  
  /* Actualitzem la relacio de veinatge */
  t1->t[i] = t2;
  
  /* Busquem els vertexs que es corresponen */
  
  for (i=0; (i<3) && (t2->v[i]!=v2) ; i++);
  
  assertp (i<3, "Triangles no veins");
  assertp (t2->v[(i+1)%3]==v1, "Triangles no veins");
  
  /* Actualitzem la relacio de veinatge */
  t2->t[i] = t1;
}

void
ModifVertexTriangle(cdtTriangle t, int i, cdtVertex2D v)
{
  assertp(t!=(cdtTriangle)NULL, "Triangle no valid");
  t->v[i] = v;
}

void
PosaMarcaTriangle(cdtTriangle t, int m)
{
  assertp(t!=(cdtTriangle)NULL, "Triangle no valid");
  t->marca = m;
} 

void
FixaAresta(cdtTriangle t1, cdtTriangle t2)
{
  short i;
  
  for (i=0; (i<3) && (t1->t[i]!=t2); i++);
  
  assertp(i<3, "Aresta no existent");
  
  t1->ar_fixa[i] = True;
  
  for (i=0; (i<3) && (t2->t[i]!=t1); i++);
  
  assertp(i<3, "Aresta no existent");
  
  t2->ar_fixa[i] = True;
}

cdtTriangulation
IniTriangulacio(cdtTriangle t)
{
  cdtTriangulation tmp;
  
  /* Busquem memoria lliure */
  
  tmp = (cdtTriangulation) malloc( sizeof (struct TTNode));
  assertp( tmp != (cdtTriangulation)NULL, "Falta memoria");
  
  /* formem el triangle inicial */
  
  tmp->trian_fi = tmp->trian_ini = t;
  tmp->ntrian = 1;
  
  return tmp;
}

void
AfegirTriangle(cdtTriangulation TT, cdtTriangle t)
{
  /* Garantim que el primer dels triangles (l'inicial) queda sempre
     al principi de la llista */
  
  t->seg_trian = (cdtTriangle)NULL;
  t->ant_trian = TT->trian_fi;
  TT->trian_fi->seg_trian = t;
  TT->trian_fi = t;
  TT->ntrian++;
}

void
TreureTriangle(cdtTriangulation TT, cdtTriangle t)
{
  cdtTriangle ts, ta;
  int i, j;
  
  /* Actualitzem la relacio de veins */
  
  for (i=0; i<3; i++) {
    ts = t->t[i];
    if (ts!=(cdtTriangle)NULL) {
      for (j=0; ts->t[j]!=t; j++);
      ts->t[j] = (cdtTriangle)NULL;
    }
  }
  
  /* Treiem el triangle de la llista */
  
  ts = t->seg_trian;
  ta = t->ant_trian;
  
  if (ts!=(cdtTriangle)NULL) {
    ts->ant_trian = ta;
  } else {
    assertp(TT->trian_fi == t, "Ui ara");
    TT->trian_fi = ta;
  }
  
  if (ta!=(cdtTriangle)NULL) {
    ta->seg_trian = ts;
  } else {
    assertp(TT->trian_ini == t, "Ui ara");
    TT->trian_ini = ts;
  }
  
  (TT->ntrian)--;
    
    /* Alliberem memoria */
    
    free(t);
}

void
cdtDeleteTriangulation(cdtTriangulation TT)
{
  cdtTriangle t, ts;
  
  t = TT->trian_ini;
  while (t!=NULL){
    ts = t->seg_trian;
    free(t);
    t = ts;
  }
  
  free(TT);
}

/*******************************************/
/******** Funcions de consulta *************/
/*******************************************/

cdtBoolean
TriangleBuit(cdtTriangle t)
{
  return t == (cdtTriangle)NULL;
}

cdtTriangle
TriangleVei(cdtTriangle t, int i)
{
  assertp (t!=NULL, "Triangle buit");
  
  return t->t[i];
}

cdtVertex2D
VertexTriangle(cdtTriangle t, int i)
{
  assertp (t!=NULL, "Triangle buit"); 
  
  return t->v[i];
}

cdtBoolean
ArestaFixa(cdtTriangle t1, cdtTriangle t2)
{
  int i;
  
  assertp (t1!=NULL, "Triangle buit"); 
  
  for (i=0; (i<3) && t1->t[i]!=t2; i++);
  
  assertp (i<3, "Triangles no veins"); 
  
  return t1->ar_fixa[i];
}

int
MarcaTriangle(cdtTriangle t)
{
  return t->marca;
}

int
NumTriangles(cdtTriangulation TT)
{
  return TT->ntrian;
}

cdtTriangle
cdtFirstTriangle(cdtTriangulation TT)
{
  return TT->trian_ini;
}

cdtBoolean
DarrerTriangle(cdtTriangle t)
{
  return t==(cdtTriangle)NULL;
}

cdtTriangle
cdtNextTriangle(cdtTriangle t)
{
  return t->seg_trian;
}

cdtTriangle
TriangleOposat(cdtTriangle t, cdtVertex2D v)
{
  int i;
  
  for (i=0; i<3 && t->v[i]!=v; i++);
  
  assertp(i<3, "Vertex no pertany al triangle");
  
  i = (i+1)%3;
  
  return t->t[i];
}

int
VertexOposat(cdtTriangle t1, cdtTriangle t2)
{
  int i;
  
  for (i=0; (i<3) && (t1->t[i]!=t2); i++);
  
  assertp(i<3, "Triangles no oposats");    
  
  return (i+2)%3;
}

/*
 * Busca un vertex comu a t1 i a t2 que estigui el mes proper possible al
 * punt (x,y)
 */
cdtVertex2D
VertexComu(cdtTriangle t1, cdtTriangle t2, float u, float v)
{
  int i, j;
  float du, dv, dmin;
  cdtVertex2D vtx, vaux;
  
  dmin = 1e10f;
  vtx = (cdtVertex2D)NULL;
  for (i=0; i<3; i++) {
    for (j=0; j<3; j++) {
      if (t1->v[i]==t2->v[j])  {
        vaux = t1->v[i];
        du = (float)fabs(vaux->u - u);
        dv = (float)fabs(vaux->v - v);
        if (du<dv)  du = dv;
        if (du<dmin)  {
          vtx = vaux;
          dmin = du;
        }
      }
    }
  }
  
  assertp(vtx!=(cdtVertex2D)NULL, "Els triangles no comparteixen cap vertex");
  
  return vtx;
}


/*******************************************/
/******** Funcions de mes alt nivell *******/
/*******************************************/

void
IntercanviaAresta(cdtTriangle t1, cdtTriangle t2)
{
  cdtTriangle t1a, t1b, t2a, t2b;
  cdtBoolean  m1a, m1b, m2a, m2b;
  cdtVertex2D v1, v2, v3, v4;
  int i;
  
  /* Intercanvia l'aresta comuna a dos triangles segons el seguent
     esquema :
     
           v2                               v2              
           /|\                              / \            
    (t1a) / | \ (t2a)                (t1a) /   \ (t2a)          
         /  |  \                          /     \             
        /   |   \                        /  t1   \               
     v3/    |    4       ====>      v3/_________4
       \ t1 | t2 /                      \         /  
        \   |   /                        \  t2   /   
         \  |  /                          \     /    
    (t1b) \ | / (t2b)                (t1b) \   / (t2b)     
           \|/                              \ /      
           v1                               v1         


     t1, t2 son els triangles
     v1, v2 son els vertexs comuns
     v3, v4 son els vertexs que unirem
     t1a, t2a, t1b, t2b son els triangles veins.

     */
  
  /* Cercem els vertexs comuns v1 i v2 */ 
  
  for (i=0; (i<3) && (t1->t[i]!=t2); i++);
  
  assertp(i<3, "Triangles no veins");
  
  assertp(!t1->ar_fixa[i], "Aresta no intercanviable");
  
  v2 = t1->v[i];
  i = (i+1) % 3;
  v1 = t1->v[i];
  t1b = t1->t[i];
  m1b = t1->ar_fixa[i];
  
  /* Els altres dos vertexs son v3 i v4 */
  
  i = (i+1) % 3;
  v3 = t1->v[i];
  t1a = t1->t[i];
  m1a = t1->ar_fixa[i];
  
  for (i=0; (i<3) && (t2->v[i]!=v1); i++);
  
  assertp (i<3, "Triangles no veins");
  
  i = (i+1) % 3;
  t2a = t2->t[i];
  m2a = t2->ar_fixa[i];
  
  assertp (t2->v[i]==v2, "Triangles no veins");
  
  i = (i+1) % 3;
  v4 = t2->v[i];
  t2b = t2->t[i];
  m2b = t2->ar_fixa[i];
  
  /* Formem els nous triangles */
  
  t1->v[0] = v3;
  t1->v[1] = v2;
  t1->v[2] = v4;   
  t1->t[0] = t1a;
  t1->t[1] = t2a;
  t1->t[2] = t2;
  t1->ar_fixa[0] = m1a;
  t1->ar_fixa[1] = m2a;
  t1->ar_fixa[2] = False;
  
  t2->v[0] = v3;
  t2->v[1] = v4;
  t2->v[2] = v1;
  t2->t[0] = t1;
  t2->t[1] = t2b;
  t2->t[2] = t1b;
  t2->ar_fixa[0] = False;
  t2->ar_fixa[1] = m2b;
  t2->ar_fixa[2] = m1b;
  
  /* Canviem les relacions de veinatge, si es que no es tracta de
     triangles exteriors */
  
  if (t2a != (cdtTriangle)NULL) {
    for (i=0; t2a->t[i] != t2; i++);
    t2a->t[i] = t1;
  }
  
  if (t1b != (cdtTriangle)NULL) {
    for (i=0; t1b->t[i] != t1; i++);
    t1b->t[i] = t2;
  }
  
  return;
}

void
DividirTriangle(cdtTriangulation TT, cdtTriangle t, cdtTriangle *t1, 
                cdtTriangle *t2, cdtVertex2D v)
{
  /* Divideix un triangle t en tres, segons el vertex v.
     se suposa que el punt v esta dins del triangle v.
     */
  
  int i;
  cdtVertex2D v1, v2, v3;
  cdtTriangle vei1, vei2, vei3;
  cdtBoolean  arf1, arf2, arf3;
  
  v1 = t->v[0];
  v2 = t->v[1];
  v3 = t->v[2];
  vei1 = t->t[0];
  vei2 = t->t[1];
  vei3 = t->t[2];
  arf1 = t->ar_fixa[0];
  arf2 = t->ar_fixa[1];
  arf3 = t->ar_fixa[2];
  
  /* Creem dos triangles nous i els afegim a la triangulacio */
  
  *t1 = CreaTriangle(v, v2, v3);
  *t2 = CreaTriangle(v, v3, v1);
  
  AfegirTriangle(TT, *t1);
  AfegirTriangle(TT, *t2);
  
  /* Actualitzem els 3 triangles */
  
  t->v[0] = v;
  t->v[1] = v1;
  t->v[2] = v2;
  
  t->t[0] = *t2;
  t->t[1] = vei1;
  t->t[2] = *t1;
  
  t->ar_fixa[0] = False;
  t->ar_fixa[1] = arf1;
  t->ar_fixa[2] = False;
  
  (*t1)->t[0] = t;
  (*t1)->t[1] = vei2;
  (*t1)->t[2] = *t2;
  
  (*t1)->ar_fixa[0] = False;
  (*t1)->ar_fixa[1] = arf2;
  (*t1)->ar_fixa[2] = False;
  
  (*t2)->t[0] = *t1;
  (*t2)->t[1] = vei3;
  (*t2)->t[2] = t;
  
  (*t2)->ar_fixa[0] = False;
  (*t2)->ar_fixa[1] = arf3;
  (*t2)->ar_fixa[2] = False;

  /* Cal canviar els veins, si es que no son NULL */
  
  if (vei2 !=(cdtTriangle)NULL) {
    for (i=0; vei2->t[i] != t; i++);
    vei2->t[i] = *t1;
  }
  if (vei3 !=(cdtTriangle)NULL) {
    for (i=0; vei3->t[i] != t; i++);
    vei3->t[i] = *t2;
  }
  
  return;
}

cdtTriangle
LocalitzaPunt(cdtTriangulation TT, cdtVertex2D v)
{
  int i;
  float x, y;
  cdtBoolean canvi;
  cdtTriangle t;
  cdtVertex2D v1, v2;
  
  x = VertexU(v);
  y = VertexV(v);
  
  t = TT->trian_ini;
  
  do {
    canvi = False;
    for (i=0; (i<3) && !canvi; i++) {
      v2 = t->v[i];
      v1 = t->v[(i+1)%3];
      if ( (VertexV(v1)-y)*(VertexU(v2)-x) > 
           (VertexU(v1)-x)*(VertexV(v2)-y) ) {
        /* Fora d'aquesta aresta, anem al triangle vei */
        t = t->t[i];
        
        assertp (t != (cdtTriangle)NULL, "Punt fora del C.H.");
        
        canvi = True;
      }
    }
  } while (canvi);
  
  /* Es dins de les tres arestes => hem trobat el triangle */
  
  return t;
}

cdtBoolean
VertexPerSobreAresta(cdtVertex2D v, cdtVertex2D v1, cdtVertex2D v2)
{
  float x, y;
  
  x = VertexU(v);
  y = VertexV(v);
  
  return (VertexV(v1)-y)*(VertexU(v2)-x) < (VertexU(v1)-x)*(VertexV(v2)-y);
}

cdtTriangle
TrobaDireccioAresta(cdtTriangle t, cdtVertex2D v1, cdtVertex2D v2)
{
  cdtVertex2D va;
  int i;
  
  for (i=0; i<3 && t->v[i]!=v1; i++);
  
  assertp (i<3, "El vertex no es del triangle");
  
  va = t->v[(i+1)%3];
  while (v2!=va && !VertexPerSobreAresta(va, v1, v2)) {
    t = t->t[i];
    for (i=0; i<3 && t->v[i]!=v1; i++);
    va = t->v[(i+1)%3];
  }
  
  if (v2==va) return t;
  
  va = t->v[(i+2)%3];
  while (v2!=va && VertexPerSobreAresta(va, v1, v2)) {
    t = t->t[(i+2)%3];
    for (i=0; i<3 && t->v[i]!=v1; i++);
    va = t->v[(i+2)%3];
  }
  
  return t;
}

/*   Rutina auxiliar per a DividirArestesTriangle   */
static float
DistanciaQ(cdtVertex2D a, cdtVertex2D b) 
{
  float aux1, aux2;
  
  aux1 = VertexU(a) - VertexU(b);
  aux2 = VertexV(a) - VertexV(b);
  
  return aux1*aux1+aux2*aux2;
}

void
DividirTriangleArestes(cdtTriangulation TT, cdtTriangle t, cdtBoolean caldiv[3], 
                       cdtVertex2D vn[3], cdtTriangle td[4])
{
  int        i, j, k, n;
  cdtVertex2D   v[3];
  cdtTriangle   tv[3];
  cdtBoolean    afix[3];
  
  /* Mirem en quin dels quatre casos estem + inicialitzacions */
  n = 0;
  for (i=0; i<3; i++) {
    if (caldiv[i]) n++;
    td[i] = (cdtTriangle)NULL;
    v[i] = VertexTriangle(t, i);
    tv[i] = TriangleVei(t, i);
    afix[i] = t->ar_fixa[i];
  }
  td[3] = (cdtTriangle)NULL;
  
  switch(n) {
  case 0:          /* cas D: no cal fer res */
    break;
  case 1:          /* cas C: 2 triangles resultants */
    i = 0;
    while (!caldiv[i]) i++;
    j = (i+1) % 3;
    k = (j+1) % 3;
    td[i] = CreaTriangle(v[i], vn[i], v[k]);
    td[j] = t;
    AfegirTriangle(TT, td[i]);
    ModifVertexTriangle(t, 0, vn[i]);
    ModifVertexTriangle(t, 1, v[j]);
    ModifVertexTriangle(t, 2, v[k]);
    t->t[0] = t->t[1] = t->t[2] = (cdtTriangle)NULL;
    t->ar_fixa[0] = t->ar_fixa[1] = t->ar_fixa[2] = False;
    ModifVeins(t, td[i], vn[i], v[k]);
    if (!TriangleBuit(tv[k])) ModifVeins(td[i], tv[k], v[k], v[i]);
    if (!TriangleBuit(tv[j])) ModifVeins(t, tv[j], v[j], v[k]);
    t->ar_fixa[0] = t->ar_fixa[1] = t->ar_fixa[2] = False;
    td[i]->ar_fixa[0] = t->ar_fixa[0] = afix[i];
    t->ar_fixa[1] = afix[j];
    td[i]->ar_fixa[2] = afix[k];
    break;
  case 2:          /* cas B: 3 triangles resultants */
    i = 0;
    while (caldiv[i]) i++;
    j = (i+1) % 3;
    k = (j+1) % 3;
    if (DistanciaQ(vn[j], v[i]) < DistanciaQ(vn[k], v[j])) {
      td[i] = CreaTriangle(vn[k], v[i], vn[j]);
      td[j] = CreaTriangle(vn[j], v[i], v[j]);
      td[k] = t;
      AfegirTriangle(TT, td[i]);
      AfegirTriangle(TT, td[j]);
      ModifVertexTriangle(t, 0, v[k]);
      ModifVertexTriangle(t, 1, vn[k]);
      ModifVertexTriangle(t, 2, vn[j]);
      t->t[0] = t->t[1] = t->t[2] = (cdtTriangle)NULL;
      ModifVeins(t, td[i], vn[k], vn[j]);
      ModifVeins(td[i], td[j], vn[j], v[i]);
      if (!TriangleBuit(tv[i])) ModifVeins(td[j], tv[i], v[i], v[j]);
      t->ar_fixa[0] = t->ar_fixa[1] = t->ar_fixa[2] = False;
      td[j]->ar_fixa[1] = afix[i];
      td[j]->ar_fixa[2] = t->ar_fixa[2] = afix[j];
      t->ar_fixa[0] = td[i]->ar_fixa[0] = afix[k];
    } else {
      td[i] = CreaTriangle(vn[k], v[i], v[j]);
      td[j] = CreaTriangle(v[j], vn[j], vn[k]);
      td[k] = t;
      AfegirTriangle(TT, td[i]);
      AfegirTriangle(TT, td[j]);
      ModifVertexTriangle(t, 0, v[k]);
      ModifVertexTriangle(t, 1, vn[k]);
      ModifVertexTriangle(t, 2, vn[j]);
      t->t[0] = t->t[1] = t->t[2] = (cdtTriangle)NULL;
      ModifVeins(t, td[j], vn[k], vn[j]);
      ModifVeins(td[j], td[i], vn[k], v[j]);
      if (!TriangleBuit(tv[i])) ModifVeins(td[i], tv[i], v[i], v[j]);
      t->ar_fixa[0] = t->ar_fixa[1] = t->ar_fixa[2] = False;
      td[i]->ar_fixa[1] = afix[i];
      td[j]->ar_fixa[0] = t->ar_fixa[2] = afix[j];
      t->ar_fixa[0] = td[i]->ar_fixa[0] = afix[k];
    }
    break;
  case 3:          /* cas A: 4 triangles resultants */
    td[0] = CreaTriangle(vn[2], v[0], vn[0]);
    td[1] = CreaTriangle(vn[0], v[1], vn[1]);
    td[2] = CreaTriangle(vn[1], v[2], vn[2]);
    td[3] = t;
    AfegirTriangle(TT, td[0]);
    AfegirTriangle(TT, td[1]);
    AfegirTriangle(TT, td[2]);	
    ModifVertexTriangle(t, 0, vn[0]);
    ModifVertexTriangle(t, 1, vn[1]);
    ModifVertexTriangle(t, 2, vn[2]);
    t->t[0] = t->t[1] = t->t[2] = (cdtTriangle)NULL;
    ModifVeins(t, td[0], vn[0], vn[2]);
    ModifVeins(t, td[1], vn[1], vn[0]);
    ModifVeins(t, td[2], vn[2], vn[1]);
    t->ar_fixa[0] = t->ar_fixa[1] = t->ar_fixa[2] = False;
    td[0]->ar_fixa[1] = td[1]->ar_fixa[0] = afix[0];
    td[1]->ar_fixa[1] = td[2]->ar_fixa[0] = afix[1];
    td[2]->ar_fixa[1] = td[0]->ar_fixa[0] = afix[2];
    break;
  default:
    assertp(False, "Aixo no pot passar i a mes es impossible");
  }
  
  return; 
}


static void
TrobaTrianglesLimVertex(cdtTriangulation TT, cdtVertex2D v, cdtTriangle *t1, 
                        cdtTriangle *t2, cdtVertex2D *v1, cdtVertex2D *v2)
{
  cdtTriangle  taux, t;
  cdtBoolean   trobat;
  int       i;
  
  /* Busquem un triangle de la triangulacio que contingui el vertex */
  t = cdtFirstTriangle(TT);
  for (i=0; i<3 && t->v[i]!=v; i++);
  trobat = i<3;
  while (!trobat) {
    t = cdtNextTriangle(t);
    assertp(t!=(cdtTriangle)NULL, "El vertex no es de la triangulacio");
    for (i=0; i<3 && t->v[i]!=v; i++);
    trobat = i<3;
  }
  taux = t;
  
  assertp (i<3, "El vertex no es del triangle");
  
  while (!TriangleBuit(t->t[i])) {
    t = t->t[i];
    assertp(t!=taux, "El vertex no es del contorn de la triangulacio");
    for (i=0; i<3 && t->v[i]!=v; i++);
  }
  *t1 = t;
  *v1 = t->v[(i+1)%3];
  
  t = taux;
  for (i=0; i<3 && t->v[i]!=v; i++);
  
  while (!TriangleBuit(t->t[(i+2)%3])) {
    t = t->t[(i+2)%3];
    assertp(t!=taux, "El vertex no es del contorn de la triangulacio");
    for (i=0; i<3 && t->v[i]!=v; i++);
  }
  *t2 = t;
  *v2 = t->v[(i+2)%3];
}

void
BuscarPuntTriangleTriangulacio(cdtTriangulation TT, cdtVertex2D v1, cdtVertex2D v2,
                               cdtTriangle *t, cdtVertex2D *v)
{
  cdtTriangle  taux1, taux2;
  cdtVertex2D  vaux1, vaux2;
  float     vect1[2], vect2[2], m1, m2;
  
  TrobaTrianglesLimVertex(TT, v1, &taux1, &taux2, &vaux1, &vaux2);
  
  vect1[0] = VertexU(v2)-VertexU(v1);
  vect1[1] = VertexV(v2)-VertexV(v1);
  vect2[0] = VertexU(vaux1)-VertexU(v1);
  vect2[1] = VertexV(vaux1)-VertexV(v1);
  m1 = vect1[0]*vect2[0]+vect1[1]*vect2[1];
  vect2[0] = VertexU(vaux2)-VertexU(v1);
  vect2[1] = VertexV(vaux2)-VertexV(v1);
  m2 = vect1[0]*vect2[0]+vect1[1]*vect2[1];
  
  if (m1>m2) {
    *v = vaux1;
    *t = taux2;
  } else {
    *v = vaux2;
    *t = taux2;
  }
}

/****** EOF triangles.c ******/
