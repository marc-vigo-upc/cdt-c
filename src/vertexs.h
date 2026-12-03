/* vertexs.h :: Estructures de vertexs 2D i 3D */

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

#ifndef VERTEXS_H
#define VERTEXS_H

#include <stdlib.h>

struct auxV3D { 
    float x, y, z;  
    int idx;                         /* Informacio adicional */
};
typedef struct auxV3D *cdtVertex3D;

struct auxV2D {
    float u, v;
    cdtVertex3D repr;                /* Informacio adicional */
};
typedef struct auxV2D *cdtVertex2D;

cdtVertex2D cdtCreateVertex2D(float, float);
cdtVertex3D cdtCreateVertex3D(float, float, float);

#define DestruirVertex2D(v)  free(v)
#define DestruirVertex3D(v)  free(v)

#define VertexU(vtx) ((vtx)->u)
#define VertexV(vtx) ((vtx)->v)
#define Vertex3DRepresentant(vtx) ((vtx)->repr)
#define TeVertex3DRepresentant(vtx) ((vtx)->repr != (cdtVertex3D)NULL)

#define VertexX(vtx) ((vtx)->x)
#define VertexY(vtx) ((vtx)->y)
#define VertexZ(vtx) ((vtx)->z)
#define cdtVertex3DIndex(vtx) ((vtx)->idx)

void ModifCoordsVertex2D(cdtVertex2D, float, float);
void ModifCoordsVertex3D(cdtVertex3D, float, float, float);

#define SetVertex3DRepresentant(vtx, r)  ((vtx)->repr = (r))
#define cdtSetVertex3DIndex(vtx, i) ((vtx)->idx = (i))

#endif /* VERTEXS_H */
