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

/*
 *    llista.h : Estructura de llista d'apuntadors
 *               doblement enllacades. 
 *               Pensada per fer llistes generiques (llistes de qualsevol 
 *               cosa).
 */

#ifndef LLISTA_INCLUDED
#define LLISTA_INCLUDED

#include <stdio.h>
#include "boolean.h"

struct NodeL {
    void *apu;
    struct NodeL *seg;
    struct NodeL *ant;
};

struct NodeLlista {
    struct NodeL *ini;
    struct NodeL *fi;
};

typedef struct NodeLlista *Llista;
typedef struct NodeL *ElemL;

Llista LlistaBuida(void);
ElemL AfegirIniciLlista(Llista, void *);
ElemL AfegirFinalLlista(Llista, void *);
ElemL InsertarLlista(Llista, ElemL, void *);
void TreureLlista(Llista, ElemL);
ElemL PrimerElemLlista(Llista);
ElemL DarrerElemLlista(Llista);
ElemL SeguentElemLlista(ElemL);
ElemL AnteriorElemLlista(ElemL);
cdtBoolean ElemBuitLlista(ElemL);
void *ApuntadorElemLlista(ElemL);
void DestruirLlista(Llista);

#endif /* LLISTA_INCLUDED */
