/*
 *    llista.c : Estructura de llista d'apuntadors
 *               doblement enllacades. 
 *               Pensada per fer llistes generiques (llistes de qualsevol 
 *               cosa).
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

#include <stdio.h>
#include <stdlib.h>
#include "llista.h"
#include "assertp.h"


static ElemL CreaElemL(void *p)
{
    ElemL tmp;

    tmp = (ElemL) malloc( sizeof (struct NodeL));
    assertp( tmp != (ElemL)NULL, "Falta Memoria");

    tmp->apu = p;
    tmp->seg = tmp->ant = (ElemL)NULL;
    
    return tmp;
}


Llista LlistaBuida(void)
{
    Llista tmp;

    tmp = (Llista) malloc( sizeof (struct NodeLlista));
    assertp( tmp != (Llista)NULL, "Falta Memoria");

    tmp->ini = tmp->fi = (ElemL)NULL;
    
    return tmp;
}


ElemL AfegirIniciLlista(Llista l, void *p)
{
    ElemL tmp;

    assertp(l!=(Llista)NULL, "Llista no valida");

    tmp = CreaElemL(p);

    tmp->seg = l->ini;
    if (l->ini == (ElemL)NULL) {
        l->fi = tmp;
    } else {
        l->ini->ant = tmp;
    }
    l->ini = tmp;
    
    return tmp;
}


ElemL AfegirFinalLlista(Llista l, void *p)
{
    ElemL tmp;

    assertp(l!=(Llista)NULL, "Llista no valida");

    tmp = CreaElemL(p);

    tmp->ant = l->fi;
    if (l->fi == (ElemL)NULL) {
        l->ini = tmp;
    } else {
        l->fi->seg = tmp;
    }
    l->fi = tmp;

    return tmp;
}


ElemL InsertarLlista(Llista l, ElemL antic, void *p)
{
    ElemL nou;

    assertp(l!=(Llista)NULL, "Llista no valida");
    
    if (antic == (ElemL) NULL) {
        AfegirIniciLlista(l, p);
        return antic;
    }

    nou = CreaElemL(p);

    if (antic->seg == (ElemL)NULL) {
        l->fi = nou;
    } else {
        nou->seg = antic->seg;
        antic->seg->ant = nou;
    }
    antic->seg = nou;
    nou->ant = antic;

    return nou;
}


void TreureLlista(Llista l, ElemL e)
{
    ElemL seg, ant;

    assertp(e!=(ElemL)NULL, "Element de la llista no valid");
    assertp(l!=(Llista)NULL, "Llista no valida");

    seg = e->seg;
    ant = e->ant;

    if (seg == (ElemL)NULL) {
        l->fi = ant;
    } else {
        seg->ant = ant;
    }

    if (ant == (ElemL) NULL) {
        l->ini = seg; 
    } else {
        ant->seg = seg;
    }

    free(e);
}


ElemL PrimerElemLlista(Llista l)
{
    assertp(l!=(Llista)NULL, "Llista no valida");

    return l->ini;
}


ElemL DarrerElemLlista(Llista l)
{
    assertp(l!=(Llista)NULL, "Llista no valida");

    return l->fi;
}


ElemL SeguentElemLlista(ElemL e)
{
    assertp(e!=(ElemL)NULL, "Element de la llista no valid");

    return e->seg;
}


ElemL AnteriorElemLlista(ElemL e)
{
    assertp(e!=(ElemL)NULL, "Element de la llista no valid");

    return e->ant;
}


cdtBoolean
ElemBuitLlista(ElemL e)
{
    return e==(ElemL)NULL;
}


void * ApuntadorElemLlista(ElemL e)
{
    assertp(e!=(ElemL)NULL, "Element de la llista no valid");

    return e->apu;
}


void DestruirLlista(Llista l)
{
    ElemL e, es;

    assertp(l!=(Llista)NULL, "Llista no valida");

    e = l->ini;
    while (e!=(ElemL)NULL) {
        es = e->seg;
        free(e);
        e = es;
    }
    free(l);
}


/**EOF llista.c**/
