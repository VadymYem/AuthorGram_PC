# Built from sources so no Python, CTest or dictionary compilation is needed.
set(authorgram_opencc_loc ${CMAKE_CURRENT_LIST_DIR}/../ThirdParty/OpenCC)
set(authorgram_opencc_src ${authorgram_opencc_loc}/src)
set(authorgram_marisa_loc ${authorgram_opencc_loc}/deps/marisa-0.3.1)
set(authorgram_opencc_gen ${CMAKE_CURRENT_BINARY_DIR}/authorgram_opencc)

add_library(authorgram_opencc STATIC)
add_library(AuthorGram::OpenCC ALIAS authorgram_opencc)

target_sources(authorgram_opencc
PRIVATE
    ${authorgram_opencc_src}/BinaryDict.cpp
    ${authorgram_opencc_src}/Config.cpp
    ${authorgram_opencc_src}/Conversion.cpp
    ${authorgram_opencc_src}/ConversionAmbiguities.cpp
    ${authorgram_opencc_src}/ConversionCandidates.cpp
    ${authorgram_opencc_src}/ConversionChain.cpp
    ${authorgram_opencc_src}/Converter.cpp
    ${authorgram_opencc_src}/DartsDict.cpp
    ${authorgram_opencc_src}/Dict.cpp
    ${authorgram_opencc_src}/DictConverter.cpp
    ${authorgram_opencc_src}/DictEntry.cpp
    ${authorgram_opencc_src}/DictGroup.cpp
    ${authorgram_opencc_src}/Lexicon.cpp
    ${authorgram_opencc_src}/MarisaDict.cpp
    ${authorgram_opencc_src}/MaxMatchSegmentation.cpp
    ${authorgram_opencc_src}/PhraseExtract.cpp
    ${authorgram_opencc_src}/PipelineConverter.cpp
    ${authorgram_opencc_src}/PluginSegmentation.cpp
    ${authorgram_opencc_src}/PrefixMatch.cpp
    ${authorgram_opencc_src}/ResourceProvider.cpp
    ${authorgram_opencc_src}/Segmentation.cpp
    ${authorgram_opencc_src}/SerializableDict.cpp
    ${authorgram_opencc_src}/SerializedValues.cpp
    ${authorgram_opencc_src}/SimpleConverter.cpp
    ${authorgram_opencc_src}/SingleStageConverter.cpp
    ${authorgram_opencc_src}/TextDict.cpp
    ${authorgram_opencc_src}/UTF8StringSlice.cpp
    ${authorgram_opencc_src}/UTF8Util.cpp
    ${authorgram_marisa_loc}/lib/marisa/agent.cc
    ${authorgram_marisa_loc}/lib/marisa/keyset.cc
    ${authorgram_marisa_loc}/lib/marisa/trie.cc
    ${authorgram_marisa_loc}/lib/marisa/grimoire/io/mapper.cc
    ${authorgram_marisa_loc}/lib/marisa/grimoire/io/reader.cc
    ${authorgram_marisa_loc}/lib/marisa/grimoire/io/writer.cc
    ${authorgram_marisa_loc}/lib/marisa/grimoire/trie/louds-trie.cc
    ${authorgram_marisa_loc}/lib/marisa/grimoire/trie/tail.cc
    ${authorgram_marisa_loc}/lib/marisa/grimoire/vector/bit-vector.cc
)

include(GenerateExportHeader)
generate_export_header(authorgram_opencc
    BASE_NAME OPENCC
    EXPORT_MACRO_NAME OPENCC_EXPORT
    EXPORT_FILE_NAME ${authorgram_opencc_gen}/Opencc_Export.h
    STATIC_DEFINE Opencc_BUILT_AS_STATIC
)

target_include_directories(authorgram_opencc SYSTEM
PUBLIC
    ${authorgram_opencc_src}
    ${authorgram_opencc_gen}
PRIVATE
    ${authorgram_marisa_loc}/include
    ${authorgram_marisa_loc}/lib
    ${authorgram_opencc_loc}/deps/rapidjson-1.1.0
    ${authorgram_opencc_loc}/deps/darts-clone-0.32h/include
)

target_compile_definitions(authorgram_opencc
PUBLIC
    Opencc_BUILT_AS_STATIC
PRIVATE
    OPENCC_VERSION="1.4.2"
)

if (MSVC)
    target_compile_options(authorgram_opencc PRIVATE /utf-8)
    target_compile_definitions(authorgram_opencc PRIVATE _CRT_SECURE_NO_WARNINGS)
endif()
if (NOT WIN32)
    target_link_libraries(authorgram_opencc PRIVATE ${CMAKE_DL_LIBS})
endif()

set_target_properties(authorgram_opencc PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    POSITION_INDEPENDENT_CODE ON
    COMPILE_WARNING_AS_ERROR OFF
)
