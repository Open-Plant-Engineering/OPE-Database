cmake_minimum_required(VERSION 3.15)
project(OPE-Database)

add_subdirectory(OPE_DB)
# add_subdirectory(OPE_DBClient)
# 
# # Optional: allow turning off tests with -DBUILD_TESTING=OFF
# if (BUILD_TESTING)
#   include(CTest)
#   add_subdirectory(Tests)
# endif()

find_package(GTest CONFIG REQUIRED)
