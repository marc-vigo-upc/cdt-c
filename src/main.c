/* -- main.c */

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

#define MAIN 1

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "delaunay.h"
#include "pdinscc.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif


/*
 * Creates a single square face with a hole
 */
cdtFace
ConstruirCara(void) {

  cdtFace face;
  cdtPolygon pol;
  
  face = cdtCreateFace();
  pol = cdtCreatePolygon();
  cdtAddVertexPolygon(pol, cdtCreateVertex2D( 0,  0));
  cdtAddVertexPolygon(pol, cdtCreateVertex2D(10,  0));
  cdtAddVertexPolygon(pol, cdtCreateVertex2D(10, 10));
  cdtAddVertexPolygon(pol, cdtCreateVertex2D( 0, 10));
  cdtSetExteriorPolygon(face, pol);
  pol = cdtCreatePolygon();
  cdtAddVertexPolygon(pol, cdtCreateVertex2D( 3,  3));
  cdtAddVertexPolygon(pol, cdtCreateVertex2D( 7,  3));
  cdtAddVertexPolygon(pol, cdtCreateVertex2D( 7,  7));
  cdtAddVertexPolygon(pol, cdtCreateVertex2D( 3,  7));
  AfegirForatCara(face, pol);
  
  return face;
}


/*
 * Creates a list of random vertices
 */
static Llista2D CalculaVertexs(int n) {

    Llista2D ll;
    int j;
    float u, v;

    srand(45);
    
    ll = Llista2DBuida();

    for (j=0; j<n; j++) {
        u = (float)rand() / (float)RAND_MAX;
        v = (float)rand() / (float)RAND_MAX;
        LLAfegirIniciVertex2D(ll, cdtCreateVertex2D(u, v));
    }

    return ll;
}

/*
 * Creates a list of edges
 */
static Llista2D CalculaArestes(void) {

    Llista2D ll;
    float u, v, r, t, ui, vi;
    int i;

    ll = Llista2DBuida();

    r = 0.5f;
    ui = 0.5f; vi = 0.5f;
    t = 0.0f;
    for (i = 0; i < 20; i++) {
        u = r * (float)sin(t) + ui;
        v = r * (float)cos(t) + vi;
        t += (float)(M_PI / 10.0);
        LLAfegirIniciVertex2D(ll, cdtCreateVertex2D(u, v));	
    }

    r = 0.2f;
    ui = 0.5f; vi = 0.5f;
    t = 0.0f;
    for (i = 0; i < 20; i++) {
        u = r * (float)sin(t) + ui;
        v = r * (float)cos(t) + vi;
        t -= (float)(M_PI / 10.0);
        LLAfegirIniciVertex2D(ll, cdtCreateVertex2D(u, v));	
    }

    return ll;
}


/* 
 *  This routine outputs the triangulation in Inventor 1.0 format 
 */
static void OutInventor(cdtTriangulation TT, Llista2D llistav, Llista2D llistaa)
{
    cdtTriangle trian;
    cdtVertex2D v1;
    FILE *fitxer;
    ElemL elm;
    intptr_t idx[3], nv = 1;
    int i;
    
    fitxer = fopen("out.iv", "w");
    if (!fitxer) {
        perror("fopen out.iv");
        return;
    }

    fprintf(fitxer, "#Inventor V1.0 ascii\n"); 
    fprintf(fitxer, "DrawStyle {\n");
    fprintf(fitxer, "   style LINES\n");
    fprintf(fitxer, "   lineWidth 1\n");
    fprintf(fitxer, "}\n");
    fprintf(fitxer, "Material {\n");
    fprintf(fitxer, "   emissiveColor 0.0 0.0 0.0\n");
    fprintf(fitxer, "}\n");

    fprintf(fitxer, "   Coordinate3 {\n"); 
    fprintf(fitxer, "      point [\n"); 

    elm = PrimerElemLlista(llistav);
    while (!ElemBuitLlista(elm)) {
        v1 = LLVertex2DElemL(elm);
        SetVertex3DRepresentant(v1, (cdtVertex3D)nv);
        nv++;
        fprintf(fitxer, "         ");
        fprintf(fitxer, "%e  ", VertexU(v1)); 
        fprintf(fitxer, "%e  ", VertexV(v1)); 
        fprintf(fitxer, "%e  ", 0.0);
        elm = SeguentElemLlista(elm);
        fprintf(fitxer, ",\n");
    }
    elm = PrimerElemLlista(llistaa);
    while (!ElemBuitLlista(elm)) {
        v1 = LLVertex2DElemL(elm);
        SetVertex3DRepresentant(v1, (cdtVertex3D)nv);
        nv++;
        fprintf(fitxer, "         ");
        fprintf(fitxer, "%e  ", VertexU(v1)); 
        fprintf(fitxer, "%e  ", VertexV(v1)); 
        fprintf(fitxer, "%e  ", 0.0);
        elm = SeguentElemLlista(elm);
        if (!ElemBuitLlista(elm)) fprintf(fitxer, ",\n");
    }
    fprintf(fitxer, "\n");
    fprintf(fitxer, "      ]\n"); 
    fprintf(fitxer, "   }\n"); 

    fprintf(fitxer, "     IndexedFaceSet {\n"); 
    fprintf(fitxer, "       coordIndex [\n"); 

    trian = cdtFirstTriangle(TT);
    while (!DarrerTriangle(trian)) {
        for (i = 0; i < 3; i++) {
            idx[i] = (intptr_t)Vertex3DRepresentant(VertexTriangle(trian, i));
        }
        if (idx[0] != 0 && idx[1] != 0 && idx[2] != 0) {
            fprintf(fitxer, "         ");
            fprintf(fitxer, "%ld, %ld, %ld, -1", (long)(idx[0] - 1), (long)(idx[1] - 1), (long)(idx[2] - 1));
            fprintf(fitxer, ",\n");
        }
        trian = cdtNextTriangle(trian);
    }

    fprintf(fitxer, "\n");
    fprintf(fitxer, "       ]\n"); 
    fprintf(fitxer, "     }\n");
 
    fprintf(fitxer, "DrawStyle {\n");
    fprintf(fitxer, "   style LINES\n");
    fprintf(fitxer, "   lineWidth 3\n");
    fprintf(fitxer, "}\n");

    fprintf(fitxer, "\n");
    fprintf(fitxer, "IndexedLineSet {\n");
    fprintf(fitxer, " coordIndex [\n");

    elm = PrimerElemLlista(llistaa);
    idx[0] = (intptr_t)Vertex3DRepresentant(LLVertex2DElemL(elm));
    elm = SeguentElemLlista(elm); 
    while (!ElemBuitLlista(elm)) {
        idx[1] = (intptr_t)Vertex3DRepresentant(LLVertex2DElemL(elm));
        fprintf(fitxer, "         ");
        fprintf(fitxer, "%ld, %ld, -1", (long)(idx[0] - 1), (long)(idx[1] - 1));
        fprintf(fitxer, ",\n");
        idx[0] = idx[1];
        elm = SeguentElemLlista(elm);
    }
    elm = PrimerElemLlista(llistaa);
    idx[1] = (intptr_t)Vertex3DRepresentant(LLVertex2DElemL(elm));
    fprintf(fitxer, "         ");
    fprintf(fitxer, "%ld, %ld, -1", (long)(idx[0] - 1), (long)(idx[1] - 1));
    fprintf(fitxer, ",\n");

    fprintf(fitxer, "\n");
    fprintf(fitxer, "       ]\n"); 
    fprintf(fitxer, "     }\n");
    fclose(fitxer);
}

int main(void) {
    
    Llista2D interiorVertices;
    Llista2D edges;
    cdtTriangulation triangulation;
    ElemL elm, elm2;

    interiorVertices = CalculaVertexs(5);
    edges = CalculaArestes();

    /* NOTE */
    /* If you want to use the routines to triangulate a face, simply call 
       function cdtDelaunayFace or cdtDelaunayFaceInteriorVertices (if 
       Steiner points are required). For example:
       
       cdtFace face = ConstruirCara();
       triangulation = cdtDelaunayFace(face, RUTDIST, 
                                       NULLADDITIONALDATA);

       Otherwise, the coordinates of the vertices must be normalized
       and use cdtSuperTrianIni, cdtAddPointDelaunayTriangulation,
       cdtAddEdgeDelaunayTriangulation and cdtDeleteExteriorTriangles
       as follows:
     */

    triangulation = cdtSuperTrianIni();

    elm = PrimerElemLlista(edges);
    cdtAddPointDelaunayTriangulation(triangulation, LLVertex2DElemL(elm),
                                     RUTDIST, NULLADDITIONALDATA);
    elm2 = SeguentElemLlista(elm);
    while (!ElemBuitLlista(elm2)) {
      cdtAddPointDelaunayTriangulation(triangulation, LLVertex2DElemL(elm2),
                                       RUTDIST, NULLADDITIONALDATA);
      cdtAddEdgeDelaunayTriangulation(triangulation, LLVertex2DElemL(elm),
                                      LLVertex2DElemL(elm2),
                                      RUTDIST, NULLADDITIONALDATA);
      elm = elm2;
      elm2 = SeguentElemLlista(elm2);
    }
    cdtAddEdgeDelaunayTriangulation(triangulation, LLVertex2DElemL(elm),
                                    LLVertex2DElemL(PrimerElemLlista(edges)),
                                    RUTDIST, NULLADDITIONALDATA);

    elm = PrimerElemLlista(interiorVertices);
    while (!ElemBuitLlista(elm)) {
      cdtAddPointDelaunayTriangulation(triangulation, LLVertex2DElemL(elm),
                                       RUTDIST, NULLADDITIONALDATA);
      elm = SeguentElemLlista(elm);
    }

    cdtDeleteExteriorTriangles(triangulation);

    /* END_NOTE */
    

    OutInventor(triangulation, interiorVertices, edges);
    
    cdtDeleteTriangulation(triangulation);

    return 0;
}
