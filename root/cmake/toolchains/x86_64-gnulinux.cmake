set(SYSTEM_NAME "GNU/Linux")

# Expected to run on every AMD CPU starting from Vishera and Intel CPU starting on Haswell
set(COMPILATION_FLAGS -mfma -mpclmul -mf16c)

set(CMAKE_SYSTEM_NAME "Linux")
set(CMAKE_SYSTEM_PROCESSOR "x86_64")
add_compile_options(${COMPILATION_FLAGS})

# 6.12 GNU/Linux kernel is required due to io_uring support.
set(SYSTEM_TARGET_KERNEL_REQUIREMENT_VERSION_MAJOR 6)
set(SYSTEM_TARGET_KERNEL_REQUIREMENT_VERSION_MINOR 12)