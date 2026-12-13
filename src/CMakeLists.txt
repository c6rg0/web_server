set(CMAKE_VERBOSE_MAKEFILE ON)

add_executable(web-server
    main.cpp
    server.cpp
    request.cpp
    response.cpp
)

install(TARGETS web-server RUNTIME DESTINATION bin)

option(ENABLE_TESTS "Enable tests" OFF)
if (${ENABLE_TESTS})
    enable_testing()
    add_subdirectory(tests)
endif()
