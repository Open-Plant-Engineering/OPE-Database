
# unit/CMakeLists.txt

set(TEST_INCLUDES
  ${PROJECT_SOURCE_DIR}/include
)

function(add_unit_test NAME)
  add_executable(${NAME} ${ARGN})
  target_link_libraries(${NAME} PRIVATE OPE_DB_lib GTest::gtest GTest::gtest_main)
  target_include_directories(${NAME} PRIVATE ${TEST_INCLUDES})
  include(GoogleTest)
  gtest_discover_tests(${NAME}
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    DISCOVERY_TIMEOUT 60
  )
endfunction()

add_unit_test(test_sqlite_database_basic   db/test_sqlite_database_basic.cpp)
add_unit_test(test_sqlite_database_columns db/test_sqlite_database_columns.cpp)
add_unit_test(test_sqlite_database_rows    db/test_sqlite_database_rows.cpp)
add_unit_test(test_sqlite_database_search  db/test_sqlite_database_search.cpp)
add_unit_test(test_sqlite_database_bulk    db/test_sqlite_database_bulk.cpp)
