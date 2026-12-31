# Hand-written build pieces the generator does not produce: zlib for gzip decoding, the WebSocket feeder library and the test programs.

# zlib backs the SDK's gzip decoder for cpprestsdk builds without built-in compression
find_package(ZLIB REQUIRED)
target_link_libraries(upstox_cpp PUBLIC ZLIB::ZLIB)

option(UPSTOX_BUILD_FEEDER "Build upstox_cpp_feeder (market data and portfolio streamers; needs Protobuf)" ON)
option(UPSTOX_BUILD_TESTS "Build the unit tests and the sanity programs" OFF)

if(UPSTOX_BUILD_FEEDER)
    # protobuf's own CMake config pairs protoc with the matching runtime; FindProtobuf may mix versions found on PATH
    find_package(Protobuf CONFIG)
    if(NOT Protobuf_FOUND)
        find_package(Protobuf REQUIRED)
    endif()

    add_library(upstox_cpp_feeder
        src/feeder/Streamer.cpp
        src/feeder/MarketDataStreamerV3.cpp
        src/feeder/PortfolioDataStreamer.cpp
        src/feeder/detail.cpp
        proto/MarketDataFeedV3.proto
    )
    # Generated at build time: checked-in .pb.cc files only work with the protobuf version that generated them
    # Importing from the source root gives build/proto/*.pb.h in both config and module mode (module mode always adds it first)
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/proto")
    protobuf_generate(TARGET upstox_cpp_feeder LANGUAGE cpp PROTOC_OUT_DIR "${CMAKE_CURRENT_BINARY_DIR}"
        IMPORT_DIRS "${CMAKE_CURRENT_SOURCE_DIR}")
    target_include_directories(upstox_cpp_feeder
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/proto>
        PRIVATE
            ${CMAKE_CURRENT_SOURCE_DIR}/src/feeder
            # The generated .pb.cc includes "proto/MarketDataFeedV3.pb.h"
            ${CMAKE_CURRENT_BINARY_DIR}
    )
    target_link_libraries(upstox_cpp_feeder PUBLIC upstox_cpp protobuf::libprotobuf)

    install(TARGETS upstox_cpp_feeder EXPORT ${PROJECT_NAME}Targets
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
    )
    # Next to MarketDataStreamerV3.h, which includes it by its bare name
    install(FILES "${CMAKE_CURRENT_BINARY_DIR}/proto/MarketDataFeedV3.pb.h"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/${PROJECT_NAME}/feeder")
endif()

if(UPSTOX_BUILD_TESTS)
    enable_testing()
    add_executable(upstox_test test/upstox_test.cpp)
    if(UPSTOX_BUILD_FEEDER)
        target_compile_definitions(upstox_test PRIVATE UPSTOX_TEST_FEEDER)
        target_include_directories(upstox_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/feeder)
        target_link_libraries(upstox_test PRIVATE upstox_cpp_feeder)
    else()
        target_link_libraries(upstox_test PRIVATE upstox_cpp)
    endif()
    add_test(NAME upstox_test COMMAND upstox_test)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/test/sdk_tests/CMakeLists.txt")
        add_subdirectory(test/sdk_tests)
    endif()
endif()

option(UPSTOX_BUILD_EXAMPLES "Build the runnable example programs" OFF)
if(UPSTOX_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
