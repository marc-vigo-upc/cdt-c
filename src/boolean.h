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
 *  Define the Boolean data type and other relevant codes
 */

#ifndef _BOOLEAN_INCLUDED
#define _BOOLEAN_INCLUDED

/* Boolean type and constants */
typedef int cdtBoolean;

#define True  1
#define False 0

/* Function returning codes */
#define BR_OK              0
#define FORMAT_ERROR       1

#endif /* _BOOLEAN_INCLUDED */
