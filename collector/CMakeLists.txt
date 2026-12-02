add_executable(host-fp src/main.c src/domain/status.c src/application/collect_system.c)

target_include_directories(host-fp PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

if(MSVC)
  target_compile_options(host-fp PRIVATE /W4)
else()
  target_compile_options(host-fp PRIVATE -Wall -Wextra -Wpedantic)
  endif()
