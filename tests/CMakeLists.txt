add_executable(maze_tests
      main.cpp
      test_collision.cpp
      test_config.cpp
      test_exit_transition.cpp
      test_maze.cpp
      test_maze_generator.cpp
      test_maze_mesh.cpp
      test_maze_search.cpp)
  target_link_libraries(maze_tests PRIVATE maze_core maze_warnings doctest::doctest)

  add_test(NAME maze_tests COMMAND maze_tests)