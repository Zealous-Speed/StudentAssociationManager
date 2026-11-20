cmake_minimum_required(VERSION 3.10.0)

project(stulist)

add_executable(stulist
        src/main.cpp
        src/Association.cpp
        src/Mystring.cpp
        src/StudentList.cpp
        src/file_op.cpp
)

target_include_directories(stulist
        PRIVATE include
)

set_target_properties(stulist
        PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/bin"
)