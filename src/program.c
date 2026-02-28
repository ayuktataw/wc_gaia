
#include "hillman_wc.h"


int main(int argc, char ** argv)
{
	bool stdin_has_data = fn_stdin_has_data();
	fn_inteprete_options(argv, argc);
	if(stdin_has_data){
		fn_read_data_from_stdin();
	}
	else{
		fn_read_data_from_file(argv, argc);
	}
	fn_display_result(argv, argc);
	return 0;
}
