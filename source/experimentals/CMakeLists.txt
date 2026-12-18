target_sources(${CMAKE_PROJECT_NAME} PRIVATE
        #errlib.cpp
        system_locale-gnulinux.cpp
)

target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE
        tinyxml2
)