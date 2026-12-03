/* triangles.h */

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

#ifndef TRIANGLES_INCLUDED
#define TRIANGLES_INCLUDED

#include "boolean.h"
#include "vertexs.h"

struct TrianNode {
    cdtVertex2D v[3];
    struct TrianNode *t[3];
    cdtBoolean ar_fixa[3];
    int marca;
    struct TrianNode *seg_trian, *ant_trian;
};

struct TTNode {
    struct TrianNode *trian_ini;
    struct TrianNode *trian_fi;
    int ntrian;
};

/*** Tipus Publics ***/

typedef struct TrianNode *cdtTriangle; 
typedef struct TTNode    *cdtTriangulation; 

/*** Funcions Publiques ***/

cdtTriangle CreaTriangle(cdtVertex2D, cdtVertex2D, cdtVertex2D);
void ModifVeins(cdtTriangle, cdtTriangle, cdtVertex2D, cdtVertex2D);
void ModifVertexTriangle(cdtTriangle, int, cdtVertex2D);
void FixaAresta(cdtTriangle, cdtTriangle);
void PosaMarcaTriangle(cdtTriangle, int);
cdtTriangulation IniTriangulacio(cdtTriangle);
void AfegirTriangle(cdtTriangulation, cdtTriangle);
void TreureTriangle(cdtTriangulation, cdtTriangle);
void cdtDeleteTriangulation(cdtTriangulation);

cdtBoolean TriangleBuit(cdtTriangle);
cdtTriangle TriangleVei(cdtTriangle, int);
cdtVertex2D VertexTriangle(cdtTriangle, int);
cdtBoolean ArestaFixa(cdtTriangle, cdtTriangle);
int MarcaTriangle(cdtTriangle);
int NumTriangles(cdtTriangulation);
cdtTriangle cdtFirstTriangle(cdtTriangulation);
cdtBoolean DarrerTriangle(cdtTriangle);
cdtTriangle cdtNextTriangle(cdtTriangle);
cdtTriangle TriangleOposat(cdtTriangle, cdtVertex2D);
int VertexOposat(cdtTriangle, cdtTriangle);
cdtVertex2D VertexComu(cdtTriangle, cdtTriangle, float u, float v);

void IntercanviaAresta(cdtTriangle, cdtTriangle);
void DividirTriangle(cdtTriangulation, cdtTriangle, cdtTriangle *, cdtTriangle *, cdtVertex2D);
cdtTriangle LocalitzaPunt(cdtTriangulation TT, cdtVertex2D v);
cdtTriangle TrobaDireccioAresta(cdtTriangle, cdtVertex2D, cdtVertex2D);
void BuscarPuntTriangleTriangulacio(cdtTriangulation, cdtVertex2D, cdtVertex2D,
                                    cdtTriangle *, cdtVertex2D *);
cdtBoolean VertexPerSobreAresta(cdtVertex2D, cdtVertex2D, cdtVertex2D);
void DividirTriangleArestes(cdtTriangulation, cdtTriangle, cdtBoolean[3], cdtVertex2D[3], 
                            cdtTriangle[4]);

#endif /* TRIANGLES_INCLUDED */
