add_custom_target(pad_test)

add_subdirectory(Framework/Core)
add_subdirectory(Framework/Infrastructure)

add_dependencies(pad_test
   core_test
   infrastructure_test
)
