add_library(day1)
target_sources(day1
    PRIVATE
        day1.cpp
    
    PUBLIC
        FILE_SET HEADERS
        FILES
            day1.hpp
)
