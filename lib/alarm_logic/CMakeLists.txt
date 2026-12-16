# TODO: Define an alarm_logic STATIC library using src/alarm_logic.cpp.
add_library(alarm_logic
        src/alarm_logic.cpp
)

# TODO: Expose include/ to consumers using PUBLIC include directories.
target_include_directories(alarm_logic PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# TODO: Require C++17 for consumers of the public header if needed.
target_compile_features(alarm_logic PUBLIC cxx_std_17)
