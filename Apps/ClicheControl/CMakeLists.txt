add_executable(ClicheControl WIN32 Main.cpp)
target_link_libraries(ClicheControl PRIVATE GlassierApp)
glassier_target_warnings(ClicheControl)

# Shard cuts the symbol catalogs used by the program while making its release
# recipe. The generated .shard contains only recipe data; Glassier fetches the
# selected system assets into its per-user data folder on first launch.
set(CLICHECONTROL_ASSETS_ROOT "" CACHE PATH "Assets root used to make ClicheControl's Shard recipe")
if(NOT CLICHECONTROL_ASSETS_ROOT AND NOT "$ENV{GLASSIER_ASSETS}" STREQUAL "")
    set(CLICHECONTROL_ASSETS_ROOT "$ENV{GLASSIER_ASSETS}" CACHE PATH "Assets root used to make ClicheControl's Shard recipe" FORCE)
endif()
if(NOT IS_DIRECTORY "${CLICHECONTROL_ASSETS_ROOT}")
    message(FATAL_ERROR "Set CLICHECONTROL_ASSETS_ROOT (or GLASSIER_ASSETS) to an authorized Glassier assets root before building ClicheControl.")
endif()

set(_clichecontrol_recipe_inputs
    "System/Library/PrivateFrameworks/SFSymbols.framework/Versions/A/Resources/CoreGlyphs.bundle/Contents/Resources/Assets.car"
    "System/Library/PrivateFrameworks/SFSymbols.framework/Versions/A/Resources/CoreGlyphs.bundle/Contents/Resources/name_aliases.strings"
    "System/Library/PrivateFrameworks/SFSymbols.framework/Versions/A/Resources/CoreGlyphsPrivate.bundle/Contents/Resources/Assets.car"
    "System/Library/PrivateFrameworks/SFSymbols.framework/Versions/A/Resources/CoreGlyphsPrivate.bundle/Contents/Resources/name_aliases.strings"
)
foreach(_relative IN LISTS _clichecontrol_recipe_inputs)
    if(NOT EXISTS "${CLICHECONTROL_ASSETS_ROOT}/${_relative}")
        message(FATAL_ERROR "ClicheControl's Shard recipe needs ${CLICHECONTROL_ASSETS_ROOT}/${_relative}.")
    endif()
endforeach()
unset(_clichecontrol_recipe_inputs)
unset(_relative)

# glassier_program places the executable and its generated .shard together in
# GLASSIER_PROGRAMS_DIR for Release builds. Runtime lookup therefore does not
# depend on the build tree or the caller's working directory.
set(GLASSIER_KIT "${CLICHECONTROL_ASSETS_ROOT}")
glassier_program(ClicheControl)

if(WIN32)
    # A windowed executable keeps the regular C++ main entry point.
    target_link_options(ClicheControl PRIVATE -Wl,/ENTRY:mainCRTStartup)
endif()
