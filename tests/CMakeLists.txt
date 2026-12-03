# Unit tests: one executable per test_<name>.cpp file
foreach(name IN ITEMS bisection newton fixed_point config)
    add_executable(test_${name} test_${name}.cpp)
    target_link_libraries(test_${name} PRIVATE rootfinding)
    add_test(NAME ${name} COMMAND test_${name})
endforeach()

# End-to-end tests: the program must succeed on every example
file(GLOB examples ${PROJECT_SOURCE_DIR}/examples/*.cfg)
foreach(example IN LISTS examples)
    get_filename_component(name ${example} NAME_WE)
    add_test(NAME example_${name} COMMAND solver ${example})
endforeach()
