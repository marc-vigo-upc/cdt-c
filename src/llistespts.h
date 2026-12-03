/*    llistespts.h : capcaleres de les estructures de llistes de punts 2D 
 *    i 3D.
 */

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

#ifndef LLISTESPTS_INCLUDED
#define LLISTESPTS_INCLUDED

#include <stdio.h>
#include "vertexs.h"
#include "llista.h"

/* tipus i rutines publics */

typedef Llista Llista2D;
typedef Llista Llista3D;

#define Llista2DBuida() ((Llista2D)LlistaBuida())
#define LLAfegirFinalVertex2D(l,v) AfegirFinalLlista(l, (void *)(v))
#define LLAfegirIniciVertex2D(l,v) AfegirIniciLlista(l, (void *)(v))
#define LLInsertarVertex2D(l,e,v) InsertarLlista(l, e, (void *)(v))
#define LLVertex2DElemL(e) ((cdtVertex2D)ApuntadorElemLlista(e))

#define Llista3DBuida() ((Llista3D)LlistaBuida())
#define LLAfegirFinalVertex3D(l,v) AfegirFinalLlista(l, (void *)(v))
#define LLAfegirIniciVertex3D(l,v) AfegirIniciLlista(l, (void *)(v))
#define LLInsertarVertex3D(l,e,v) InsertarLlista(l, e, (void *)(v))
#define LLVertex3DElemL(e) ((cdtVertex3D)ApuntadorElemLlista(e))

#endif /* LLISTESPTS_INCLUDED */
