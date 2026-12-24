cmake_minimum_required(VERSION 3.20)
project("StudentAssociationManager" LANGUAGES CXX)

# Add each new implementation file here.
add_executable(app
        src/main.cpp
        src/Mystring.cpp
        src/StudentList.cpp
        src/Association.cpp
        src/textfile_op.cpp
)
target_include_directories(app PRIVATE include)
set_target_properties(app PROPERTIES
        CXX_STANDARD 20
        CXX_STANDARD_REQUIRED YES
        CXX_EXTENSIONS NO
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/$<CONFIG>"
)

