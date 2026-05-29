# Add executable called "helloDemo" that is built from the source files
# "demo.cxx" and "demo_b.cxx". The extensions are automatically found.
add_executable (App.bin app.cpp test_btwxt.hpp)


# === btwxt ====================================================================
add_library(fmt STATIC IMPORTED)
set_target_properties(fmt PROPERTIES IMPORTED_LOCATION /home/ico/projects/extern/btwxt/build/vendor/fmt/libfmt.a)
target_include_directories(fmt INTERFACE /home/ico/projects/extern/btwxt/vendor/fmt/include)

add_library(btwxt STATIC IMPORTED)
set_target_properties(btwxt PROPERTIES IMPORTED_LOCATION /home/ico/projects/extern/btwxt/build/src/libbtwxt.a)
target_include_directories(btwxt INTERFACE
        /home/ico/projects/extern/btwxt/vendor/courier/include
        /home/ico/projects/extern/btwxt/include)
target_link_libraries(btwxt INTERFACE fmt)

target_link_libraries (App.bin LINK_PUBLIC inderp btwxt)
