cmake_minimum_required(VERSION 3.16)
project(aison LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# deps

set(JSONCPP_WITH_TESTS                OFF CACHE INTERNAL "")
set(JSONCPP_WITH_POST_BUILD_UNITTEST  OFF CACHE INTERNAL "")
set(JSONCPP_WITH_WARNING_AS_ERROR     OFF CACHE INTERNAL "")
set(JSONCPP_WITH_STRICT_ISO           ON  CACHE INTERNAL "")
set(JSONCPP_WITH_PKGCONFIG_SUPPORT    OFF CACHE INTERNAL "")
set(JSONCPP_WITH_CMAKE_PACKAGE        OFF CACHE INTERNAL "")
set(JSONCPP_WITH_EXAMPLE              OFF CACHE INTERNAL "")
set(JSONCPP_STATIC_WINDOWS_RUNTIME    OFF CACHE INTERNAL "")
set(BUILD_SHARED_LIBS                 OFF CACHE INTERNAL "")
set(BUILD_STATIC_LIBS                 ON  CACHE INTERNAL "")
set(BUILD_OBJECT_LIBS                 OFF CACHE INTERNAL "")

add_subdirectory(third_party/jsoncpp)


include(CTest)
enable_testing()

add_executable(sandbox
  sandbox/sandbox2.cpp
)
target_include_directories(sandbox PRIVATE include)
target_link_libraries(sandbox PRIVATE jsoncpp_static)

add_test(NAME sandbox COMMAND sandbox)

add_executable(tests
  tests/schema_tests.cpp
)
target_include_directories(tests PRIVATE include third_party)
target_link_libraries(tests PRIVATE jsoncpp_static)
add_test(NAME schema_tests COMMAND tests)
add_executable(heavy_schema tests/heavy_schema.cpp)
target_link_libraries(heavy_schema PRIVATE jsoncpp_static)
target_include_directories(heavy_schema PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
