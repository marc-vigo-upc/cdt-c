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

#ifndef ASSERTP_INCLUDED
#define ASSERTP_INCLUDED

#include <stdio.h>
#include <stdlib.h>

#define assertp(cond, text) do {                                           \
    if ( !(cond) ) {                                                       \
        fprintf( stderr, "assert failed: line(%d) file(%s) problem(%s)\n", \
                 __LINE__, __FILE__, text );                               \
        abort();                                                           \
    }                                                                      \
} while (0)

#define errorp(cond, text) do {                                            \
    if ( !(cond) ) {                                                       \
        fprintf( stderr, "%s: %s\n", __FILE__, text );                    \
        exit(EXIT_FAILURE);                                                \
    }                                                                      \
} while (0)

#define warning(cond, text) do {                                           \
    if ( !(cond) ) {                                                       \
        fprintf( stderr, "warning: line(%d) file(%s) problem(%s)\n",      \
                 __LINE__, __FILE__, text );                               \
    }                                                                      \
} while (0)

#endif /* ASSERTP_INCLUDED */
