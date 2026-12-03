/* pdinscc.h :: Totes les rutines declarades aqui han de tenir el mateix
                format, el de RutCC (veure delaunay.h) */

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

#ifndef PDINSCC_INCLUDED
#define PDINSCC_INCLUDED

#include "boolean.h"
#include "vertexs.h"

float Area2Triangle(cdtVertex2D p1, cdtVertex2D p2, cdtVertex2D p3);
cdtBoolean PDinsCircumcercle(cdtVertex2D p1, cdtVertex2D p2, cdtVertex2D p3, 
                             cdtVertex2D v, void *userData);

#define RUTDIST PDinsCircumcercle
#define NULLADDITIONALDATA NULL

#endif /* PDINSCC_INCLUDED */
