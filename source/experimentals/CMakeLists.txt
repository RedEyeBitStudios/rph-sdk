target_sources(${CMAKE_PROJECT_NAME} PRIVATE
        #exception.cpp
        system_locale-gnulinux.cpp
)

target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE
        stdc++exp
)
add_subdirectory(exceptions)