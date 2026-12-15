target_sources(${TARGET_UTILITY} PRIVATE
        exception_base.cpp
)
target_link_libraries(${TARGET_UTILITY} PRIVATE
        tinyxml2
)