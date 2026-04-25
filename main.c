#include "tdiff.h"

/*
 * This program is for obtaining the difference in two times or calculating hours worked.
 * Use:
        './Program HR:MN HR:MN'
 *
 */

int main( int argc, char **argv ) {
	InputVs *ret   ;

	if ( argc < 3 || argc > 3 ) {
		printf("Usage: ./Program_name HR:MIN HR:MIN \n");
		return -1;
	}

	ret = parse_input(argc, argv);

	/*
	 *  Use result if needed : 'Ttime *result'
	 *  Set print_flag '0' for  NO-print
	*/
	
	Tdiff( ret, NULL, 1 );
	
	/* Memory allocated in parse_input() */
	free(ret);
	return  0 ;
}
		
