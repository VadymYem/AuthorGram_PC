# AuthorGram: the AuthorGram strings join the generated language keys, and
# the generated key lookup is compiled as one function per key letter
# because MSVC for arm64 rejects the single function as too large.

set(authorgram_lang_sources
    ${res_loc}/langs/lang.strings
    ${res_loc}/langs/authorgram/authorgram.strings
)
set(authorgram_lang_gen ${CMAKE_CURRENT_BINARY_DIR}/gen)
set(authorgram_lang_merged ${authorgram_lang_gen}/lang_merged.strings)
set(authorgram_lang_content "")
foreach (authorgram_lang_source ${authorgram_lang_sources})
    file(READ ${authorgram_lang_source} authorgram_lang_part)
    string(APPEND authorgram_lang_content "${authorgram_lang_part}\n")
endforeach()
file(WRITE ${authorgram_lang_merged}.tmp "${authorgram_lang_content}")
configure_file(${authorgram_lang_merged}.tmp ${authorgram_lang_merged} COPYONLY)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${authorgram_lang_sources})

generate_lang(td_lang ${authorgram_lang_merged} ${src_loc})

find_package(Python3 REQUIRED)
set(authorgram_lang_split ${authorgram_lang_gen}/authorgram_lang_auto.cpp)
set(authorgram_lang_script ${CMAKE_CURRENT_LIST_DIR}/../../tools/authorgram/split_lang_keys.py)
add_custom_command(
OUTPUT
    ${authorgram_lang_split}
COMMAND
    ${Python3_EXECUTABLE}
    ${authorgram_lang_script}
    ${authorgram_lang_gen}/lang_auto.cpp
    ${authorgram_lang_split}
COMMENT "Splitting the lang key lookup (td_lang)"
DEPENDS
    ${authorgram_lang_gen}/lang_auto.timestamp
    ${authorgram_lang_script}
)
set_source_files_properties(${authorgram_lang_gen}/lang_auto.cpp PROPERTIES HEADER_FILE_ONLY ON)
target_sources(td_lang PRIVATE ${authorgram_lang_split})
source_group("(gen)" FILES ${authorgram_lang_split})
