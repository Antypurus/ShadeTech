file(GLOB_RECURSE SHD_CORE_SOURCES CONFIGURE_DEPENDS
    core/*.cpp
    core/*.h)

# engine code, compiled once and shared by the main & test executables
add_library(shd_core STATIC ${SHD_CORE_SOURCES})
target_include_directories(shd_core PUBLIC .)
target_compile_options(shd_core PRIVATE -nostdinc++ -fno-exceptions -fno-rtti)

add_executable(main main.cpp)
target_link_libraries(main PRIVATE shd_core)
target_compile_options(main PRIVATE -nostdinc++ -fno-exceptions -fno-rtti)
target_link_options(main PRIVATE -nostdlib++)
