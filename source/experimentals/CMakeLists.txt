target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE

)
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
        fd.cpp
        fd-gnulinux.cpp

        ../exceptions/file_write_failure.cpp
        ../exceptions/file_eof.cpp
        ../exceptions/file_open_failure.cpp
)