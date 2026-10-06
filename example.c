#define SV_IMPLEMENTATION
#include "sv.h"

int main(void)
{
	StringView *sv = sv_new("Hello, world!");
	sv_slice_left(sv, 2);	
	sv_print(sv);

	free(sv);
	return 0;
}
