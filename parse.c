#include "tdiff.h"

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
