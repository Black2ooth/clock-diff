#include "tdiff.h"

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

	if (print_flag) {
		if ( ret.minutes < 10 )
			printf(" HR:MIN\n"
			       " %d:%02d\n", ret.hours, ret.minutes );
		else
			printf(" HR:MIN\n"
			       " %d:%d\n", ret.hours, ret.minutes );
		out = &ret;
	}
}
		
void MTdiff( InputVs *f, Ttime *out, short print_flag ) {

}
