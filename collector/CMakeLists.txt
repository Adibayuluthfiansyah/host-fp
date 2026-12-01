add_executable(host-fp src/main.c)

if(MSVC)
  target_compile_options(host-fp PRIVATE /W4)
else()
  target_compile_options(host-fp PRIVATE -Wall -Wextra -Wpedantic)
  endif()
