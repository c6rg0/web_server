project(tests LANGUAGES CXX)
add_executable(tests
    main.cpp 
    ../server.cpp
    ../request.cpp
    ../response.cpp
)

target_link_libraries(tests PRIVATE gtest)
add_test(tests tests)
install(TARGETS tests RUNTIME DESTINATION bin)
