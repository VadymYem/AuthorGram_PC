# Built from the pinned submodule: four C files and no configuration step.
set(authorgram_quirc_loc ${CMAKE_CURRENT_LIST_DIR}/../ThirdParty/quirc/lib)

add_library(authorgram_quirc STATIC
    ${authorgram_quirc_loc}/decode.c
    ${authorgram_quirc_loc}/identify.c
    ${authorgram_quirc_loc}/quirc.c
    ${authorgram_quirc_loc}/version_db.c
)
add_library(AuthorGram::Quirc ALIAS authorgram_quirc)

target_include_directories(authorgram_quirc SYSTEM PUBLIC ${authorgram_quirc_loc})
# Busy screenshots have far more than the 254 regions of the default build.
target_compile_definitions(authorgram_quirc PUBLIC QUIRC_MAX_REGIONS=65534)
target_compile_options(authorgram_quirc PRIVATE $<IF:$<C_COMPILER_ID:MSVC>,/w,-w>)
set_target_properties(authorgram_quirc PROPERTIES COMPILE_WARNING_AS_ERROR OFF)
