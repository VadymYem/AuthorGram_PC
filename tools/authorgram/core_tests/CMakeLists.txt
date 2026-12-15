cmake_minimum_required(VERSION 3.25)
project(authorgram_core_tests LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Sql)
find_package(OpenSSL 3 REQUIRED)

get_filename_component(repo_loc "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
set(src_loc ${repo_loc}/Telegram/SourceFiles)
set(lib_loc ${repo_loc}/Telegram)

include(${lib_loc}/cmake/authorgram_tests.cmake)
include(${lib_loc}/cmake/authorgram_opencc.cmake)
include(${lib_loc}/cmake/authorgram_quirc.cmake)
list(APPEND authorgram_test_sources ${authorgram_sql_test_sources})
list(TRANSFORM authorgram_test_sources PREPEND ${src_loc}/)

set_source_files_properties(${lib_loc}/ThirdParty/QR/cpp/qrcodegen.cpp
    PROPERTIES COMPILE_OPTIONS -w)
add_executable(test_authorgram
    ${authorgram_test_sources}
    ${lib_loc}/ThirdParty/QR/cpp/qrcodegen.cpp
    assertion_log.cpp)

target_include_directories(test_authorgram PRIVATE
    ${src_loc}
    ${lib_loc}/lib_ui
    ${lib_loc}/lib_base
    ${lib_loc}/lib_crl
    ${lib_loc}/lib_rpl
    ${lib_loc}/ThirdParty/GSL/include
    ${lib_loc}/ThirdParty/range-v3/include
    ${lib_loc}/ThirdParty/expected/include
    ${lib_loc}/ThirdParty/doctest
    ${lib_loc}/ThirdParty/QR/cpp
)

target_link_libraries(test_authorgram PRIVATE
    Qt6::Core
    Qt6::Sql
    OpenSSL::Crypto
    AuthorGram::OpenCC
    AuthorGram::Quirc)

target_compile_definitions(test_authorgram PRIVATE
    AUTHORGRAM_LANG_SOURCE_DIR="${lib_loc}/Resources/langs"
    AUTHORGRAM_OPENCC_DICTIONARY_DIR="${lib_loc}/ThirdParty/OpenCC/data/dictionary"
    AUTHORGRAM_REGDATE_POINTS="${lib_loc}/Resources/authorgram/regdate_points.json"
    AUTHORGRAM_PRESETS_DIR="${lib_loc}/Resources/authorgram/presets"
    AUTHORGRAM_RELEASE_FIXTURE="${repo_loc}/tools/authorgram/tests/fixtures/release_manifest.json"
    AUTHORGRAM_HAVE_QT_SQL
)

enable_testing()
add_test(NAME test_authorgram COMMAND test_authorgram)
