/* vertexs.c :: rutines de creacio de vertexs  2D i 3D */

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
#include "assertp.h"
#include "vertexs.h"


cdtVertex2D cdtCreateVertex2D(float u, float v)
{
    cdtVertex2D tmp;

    /* Busquem memoria lliure */
    
    tmp = (cdtVertex2D) malloc( sizeof(struct auxV2D));
    assertp(tmp!=(cdtVertex2D)NULL, "No hi ha prou memoria");

    tmp->u = u;
    tmp->v = v;
    tmp->repr = (cdtVertex3D)NULL;

    return tmp;
}


cdtVertex3D cdtCreateVertex3D(float x, float y, float z)
{
    cdtVertex3D tmp;

    /* Busquem memoria lliure */
    
    tmp = (cdtVertex3D) malloc( sizeof(struct auxV3D));
    assertp(tmp!=(cdtVertex3D)NULL, "No hi ha prou memoria");

    tmp->x = x;
    tmp->y = y;
    tmp->z = z;
    tmp->idx = -1;

    return tmp;
}


void ModifCoordsVertex2D(cdtVertex2D vtx, float u, float v)
{
    assertp(vtx!=(cdtVertex2D)NULL, "Vertex no valid");

    vtx->u = u;
    vtx->v = v;
}


void ModifCoordsVertex3D(cdtVertex3D vtx, float x, float y, float z)
{
    assertp(vtx!=(cdtVertex3D)NULL, "Vertex no valid");

    vtx->x = x;
    vtx->y = y;
    vtx->z = z;
}
