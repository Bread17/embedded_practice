add_library(Malloc Malloc_Aligned.cpp Malloc_FreeList.h Malloc_FreeList.cpp)

# Make sure the compiler can find include files for the library when
# other libraries or executables link the library. This is required
# for our unit test targets.
target_include_directories(Malloc PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
