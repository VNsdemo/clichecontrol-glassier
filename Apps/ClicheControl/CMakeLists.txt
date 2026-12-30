add_executable(ClicheControl WIN32 Main.cpp)
target_link_libraries(ClicheControl PRIVATE GlassierApp)
glassier_target_warnings(ClicheControl)
glassier_recipe(ClicheControl)

if(WIN32)
    # A windowed executable keeps the regular C++ main entry point.
    target_link_options(ClicheControl PRIVATE -Wl,/ENTRY:mainCRTStartup)
endif()
