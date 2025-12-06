cmake_minimum_required(VERSION 3.16)
project(aison LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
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

# sandbox

add_executable(sandbox
  sandbox/sandbox.cpp
)

# test

# option(AISON_BUILD_TESTS "Build Aison tests" ON)
# option(AISON_ENABLE_ASAN "Build with AddressSanitizer" OFF)
# option(AISON_ENABLE_UBSAN "Build with UndefinedBehaviorSanitizer" OFF)
# option(AISON_ENABLE_LSAN "Build with LeakSanitizer (Linux only)" OFF)


# if(AISON_BUILD_TESTS)
#   include(CTest)
#   enable_testing()

#   if(AISON_ENABLE_ASAN)
#     target_compile_options(aison-test PRIVATE -fsanitize=address)
#     target_link_options(aison-test PRIVATE -fsanitize=address)
#   endif()

#   if(AISON_ENABLE_UBSAN)
#     target_compile_options(aison-test PRIVATE -fsanitize=undefined)
#     target_link_options(aison-test PRIVATE -fsanitize=undefined)
#   endif()

#   if(AISON_ENABLE_LSAN AND NOT APPLE)
#     target_compile_options(aison-test PRIVATE -fsanitize=leak)
#     target_link_options(aison-test PRIVATE -fsanitize=leak)
#   endif()

#   add_test(NAME aison-test COMMAND aison-test)
# endif()
