/* pdinscc.c :: rutines de calcul de punt dins circumcercle segons
                les diferents distancies */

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
#include <string.h>
#include "boolean.h"
#include "assertp.h"
#include "vertexs.h"
#include "pdinscc.h"


/****************************************************************************
 *    Calcula el doble de l'area d'un triangle de vertexs a, b i c          *
 ****************************************************************************/
float Area2Triangle(cdtVertex2D p1, cdtVertex2D p2, cdtVertex2D p3)
{
    double a[2], b[2], c[2];

    a[0] = VertexU(p1);    a[1] = VertexV(p1);
    b[0] = VertexU(p2);    b[1] = VertexV(p2);
    c[0] = VertexU(p3);    c[1] = VertexV(p3);

    return (float)((b[0]*a[1]+c[0]*b[1]+a[0]*c[1])-(a[0]*b[1]+b[0]*c[1]+c[0]*a[1]));
}

/****************************************************************************
 *    Calcula si un punt 2D esta dins del circumcercle d'un triangle.       *
 *    (per a Delaunay amb distancia convencional)                           *
 ****************************************************************************/
cdtBoolean
PDinsCircumcercle(cdtVertex2D p1, cdtVertex2D p2, cdtVertex2D p3, 
                  cdtVertex2D v, void *userData)
{
    float x1, y1, x2, y2, x3, y3, xp, yp, 
          sina, cosa, sinb, cosb,
          x13, y13, x23, y23, x1p, y1p, x2p, y2p;

    (void)userData;

    xp = VertexU(v);       yp = VertexV(v);
    x1 = VertexU(p1);      y1 = VertexV(p1);
    x2 = VertexU(p2);      y2 = VertexV(p2);
    x3 = VertexU(p3);      y3 = VertexV(p3);

    x13 = x1-x3;  y13 = y1-y3;
    x23 = x2-x3;  y23 = y2-y3;
    x1p = x1-xp;  y1p = y1-yp;
    x2p = x2-xp;  y2p = y2-yp;

    cosa = x13*x23+y13*y23;
    cosb = x2p*x1p+y1p*y2p;

    if (cosa >= 0.0f && cosb >= 0.0f) return False;
    if (cosa < 0.0f && cosb < 0.0f) return True;
    
    sina = x13*y23-x23*y13;
    sinb = x2p*y1p-x1p*y2p;

    return sina*cosb+sinb*cosa < 0.0f;
}

/* EOF */
