#include <format>

int main()
{
#if __cpp_lib_format < 202603L
	#error "std::dynamic_format is required."
#endif
	return 0;
}