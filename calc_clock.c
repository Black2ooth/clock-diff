#include <stdio.h>
#include <stdlib.h>
/*
 * This program is for obtaining the difference in two times or calculating hours worked.
 * Use:
        './Program HR:MN HR:MN'
 *
 */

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

void Tdiff( InputVs *f, Ttime *out, short print_flag ) {
	int   t1g = 0     ;
	Ttime ret = {0}   ;
	Ttime t1  = f->T1 ;
	Ttime t2  = f->T2 ;
	int diff  = 0 ;
	int mins1=0, mins2=0 ;

	int hrs1 = t1.hours % 12; 
	int hrs2 = t2.hours % 12;
	
	if ( t1.mer == PM ) 
		mins1 = (hrs1 + 12) * 60 + t1.minutes;
	else
		mins1 = hrs1 * 60 + t1.minutes;		

	if ( t2.mer == PM ) 
		mins2 = (hrs2 + 12) * 60 + t2.minutes;
	else
		mins2 = hrs2 * 60 + t2.minutes;

	if ( mins1 > mins2 ) 
		t1g = 1;
	else 
		t1g = 0;
	
	if ( t1g ) 
		diff = mins1 - mins2 ;
	else
		diff = mins2 - mins1 ;	
	
	ret.hours   = diff / 60 ;
	ret.minutes = diff % 60 ;

	if (print_flag)
		printf(" %d:%d\n", ret.hours, ret.minutes );
	out = &ret;
}

InputVs *parse_input(int argc, char **argv ) {
	int i, j, res, res2;
	InputVs *F = NULL;
	enum Meridiem m;

	F = malloc( sizeof( InputVs ));
	
	/* Input parsing */
	for ( i=1; i<argc; i++ ) {
		/* IF == NUMBER */
		if ( argv[i][0] >= 0x30 && argv[i][0] <= 0x3A ) {
			res    = 0 ; // Hours
			res2   = 0 ; // Minutes
			
			for (       j=0; argv[i][j] != '\0'
				      && argv[i][j] != ':'
				      && argv[i][j] != 'A'
				      && argv[i][j] != 'P'; j++ ) 
				res = res * 10 + (argv[i][j] - '0');
			
			if ( argv[i][j] == ':' )
				j++;

			for (          ; argv[i][j] != '\0'
				      && argv[i][j] != 'A'
				      && argv[i][j] != 'P'; j++ ) 
				res2 = res2 * 10 + (argv[i][j] - '0');

			for ( ; argv[i][j] == 'A' && argv[i][j] != '\0'; j++ )
				m = AM ;
			
			for ( ; argv[i][j] == 'P' && argv[i][j] != '\0'; j++ )
				m = PM ;
			
		}
		else {
			printf("Must provide numbers only\n");
			return NULL;
		}

		/* value capping */
		if ( res >= 13 || res2 >= 60 ) {
			printf("Error: One or more values exceeds the limit time-value\n");
			return NULL ;
		}

		/* Assign by values iteration */
		if ( i == 1 ) {
			F->T1.hours   = res  ;
			F->T1.minutes = res2 ;
			F->T1.mer     = m    ;
		}
		else {
			F->T2.hours   = res  ;
			F->T2.minutes = res2 ;
			F->T2.mer     = m    ;
		}				
	}
	
	return F;
}

int main( int argc, char **argv ) {
	InputVs *F   ;
	Ttime result ;

	if ( argc < 3 || argc > 3 ) {
		printf("Usage: ccalc time-value (+/-) time-2\n");
		return -1;
	}

	F = parse_input(argc, argv);

	/* Use result if needed */
	Tdiff( F, &result, 1 );
	
	/* Memory allocated in parse_input() */
	free(F);
	return  0 ;
}
		
