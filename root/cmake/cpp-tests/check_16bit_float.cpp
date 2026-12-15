#include <stdfloat>

int main()
{
#if __STDCPP_FLOAT16_T__ != 1
	#error "16-bit precision floats support required."
#endif
	return 0;
}