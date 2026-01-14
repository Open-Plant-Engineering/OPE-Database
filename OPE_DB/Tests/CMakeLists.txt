
add_executable(test_crud
  test_crud.cpp
)

target_link_libraries(test_crud
  PRIVATE
    app_lib
)

add_test(NAME crud_test COMMAND test_crud)
# You can pass environment variables to tests if needed:
# set_tests_properties(crud_test PROPERTIES ENVIRONMENT "PG_CONN=host=... user=... password=...")
