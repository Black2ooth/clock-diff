#ifndef TDIFF_H
#define TDIFF_H

#pragma once
#include <stdio.h>
#include <stdlib.h>

enum Meridiem { AM, PM };

typedef struct {
	int           hours   ;
	int           minutes ;
	enum Meridiem mer     ;	
} Ttime ;

typedef struct {
	Ttime T1;
	Ttime T2;
} InputVs ;


/* Functions Declarations */
InputVs *parse_input(int argc, char **argv );
void Tdiff( InputVs *f, Ttime *out, short print_flag );

#endif
