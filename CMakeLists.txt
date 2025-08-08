cmake_minimum_required(VERSION 3.10)


project(embedded_practice)

include_directories(Linked_List)
add_subdirectory(Circular_Buffer)
add_subdirectory(Malloc)
add_subdirectory(tests)

#add_executable(Circular_Buffer Circular_Buffer/Circular_Buffer.cpp)
target_link_libraries(Circular_Buffer)
target_link_libraries(Malloc)