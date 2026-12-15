#include <cstdint>

int main()
{
#if PTRDIFF_WIDTH < 64
	#error "Only 64-bit architectures are supported."
#endif
	return 0;
};