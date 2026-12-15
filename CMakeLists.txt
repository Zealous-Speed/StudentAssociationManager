cmake_minimum_required(VERSION 3.20)
project("StudentAssociationManager" LANGUAGES CXX)

# Add each new implementation file here.
add_library(association_core STATIC
    src/Association.cpp
    src/Mystring.cpp
    src/StudentList.cpp
    src/textfile_op.cpp
)
target_include_directories(association_core PUBLIC include)

add_executable(app src/main.cpp)
add_executable(interactive src/test.cpp)
target_link_libraries(app PRIVATE association_core)
target_link_libraries(interactive PRIVATE association_core)
target_compile_definitions(interactive PRIVATE DATA_DIR="${CMAKE_CURRENT_SOURCE_DIR}/data")

set_target_properties(association_core app interactive PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/$<CONFIG>"
)
