# Live sanity programs (ports of the Python/C SDKs' test/sdk_tests); built with -DUPSTOX_BUILD_TESTS=ON, never run by ctest.

foreach(program sanity sandbox_sanity)
    add_executable(${program} ${program}.cpp)
    target_link_libraries(${program} PRIVATE upstox_cpp)
    target_compile_options(${program} PRIVATE
        $<$<OR:$<CXX_COMPILER_ID:Clang>,$<CXX_COMPILER_ID:AppleClang>,$<CXX_COMPILER_ID:GNU>>:-Wall -Wextra>)
endforeach()
