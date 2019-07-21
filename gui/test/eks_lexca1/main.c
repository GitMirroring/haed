#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAIN_FILE
#include "includes.h"

int main(int argc, char ** argv)
{
	GArray *test=pgd_trigger_lexca_buffer_create("COLLISION(obj1,obj2) && COUNT(obj1) >= 100");
	GArray *ref=pgd_trigger_lexca_buffer_create("COLLISION(__OBJECT,__OBJECT)");

	printf("CREATED:: %p\n",test);

	pgd_trigger_lexca_buffer_print(test);
	pgd_trigger_lexca_buffer_print(ref);

	int res=pgd_trigger_lexca_buffer_compare(test,ref);
	
	printf("RES:: %d\n",res);

	return 0;
}
