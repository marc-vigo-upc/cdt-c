/* delaunay.h */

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

#ifndef _DELAUNAY_INCLUDED
#define _DELAUNAY_INCLUDED

#include "poligon.h"
#include "triangles.h"
#include "llistespts.h"

typedef cdtBoolean (*RutCC)(cdtVertex2D, cdtVertex2D, 
                            cdtVertex2D, cdtVertex2D, void *);

/* Routines used to triangulate a single face (possibly with holes)
   and a face with internal (Steiner) points : */

cdtTriangulation cdtDelaunayFace(cdtFace, RutCC, void *);
cdtTriangulation cdtDelaunayFaceInteriorVertices(cdtFace, Llista2D, RutCC, void *);

/* Routines to handle the incremental process by yourself:
   note that in this case coordinate vertices must be normalized */

cdtTriangulation cdtSuperTrianIni(void);
cdtTriangulation cdtSuperDelaunayFace(cdtFace, RutCC, void *);
cdtBoolean cdtAddPointDelaunayTriangulation(cdtTriangulation TT, cdtVertex2D v,
                                            RutCC Circumcercle,
                                            void *userData);
void cdtAddEdgeDelaunayTriangulation(cdtTriangulation TT, cdtVertex2D v1, 
                                     cdtVertex2D v2, RutCC Circumcercle,
                                     void *userData);
void cdtDeleteExteriorTriangles(cdtTriangulation TT);

#endif /* _DELAUNAY_INCLUDED */
