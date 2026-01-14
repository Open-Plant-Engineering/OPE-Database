cmake_minimum_required(VERSION 3.15)
project(OPE_DB)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PostgreSQL REQUIRED)

add_library(OPE_DB_lib STATIC
    src/db.cpp
    src/user.cpp
    src/user_repository.cpp
)

target_include_directories(OPE_DB_lib PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_include_directories(OPE_DB_lib PRIVATE ${PostgreSQL_INCLUDE_DIRS})
target_link_libraries(OPE_DB_lib PRIVATE ${PostgreSQL_LIBRARIES})
target_link_libraries(OPE_DB_lib PRIVATE PostgreSQL::PostgreSQL)

add_executable(OPE_DB src/main.cpp)
target_include_directories(OPE_DB PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_include_directories(OPE_DB_lib PRIVATE ${PostgreSQL_INCLUDE_DIRS})
target_link_libraries(OPE_DB PRIVATE ${PostgreSQL_LIBRARIES})
target_link_libraries(OPE_DB PRIVATE OPE_DB_lib)
