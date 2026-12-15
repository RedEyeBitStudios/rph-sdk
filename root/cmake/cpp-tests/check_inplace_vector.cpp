#include <inplace_vector>

int main()
{
#ifndef __cpp_lib_inplace_vector
	#error "std::inplace_vector is required."
#endif
	return 0;
}