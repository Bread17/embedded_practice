add_library(Circular_Buffer Circular_Buffer.cpp)

# Make sure the compiler can find include files for the library when
# other libraries or executables link the library. This is required
# for our unit test targets.
target_include_directories(Circular_Buffer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
