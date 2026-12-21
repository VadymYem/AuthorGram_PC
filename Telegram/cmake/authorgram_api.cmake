# AuthorGram / AuthorGram: api_id and api_hash come from PLUS_TELEGRAM_APP_ID / PLUS_TELEGRAM_APP_HASH,
# AUTHORGRAM_API_ID / AUTHORGRAM_API_HASH env vars, or Telegram/build/api_credentials.local.cmake.

set(authorgram_api_local ${CMAKE_CURRENT_SOURCE_DIR}/build/api_credentials.local.cmake)
if (EXISTS ${authorgram_api_local})
    include(${authorgram_api_local})
endif()

# Nested because -Wuninitialized flags $ENV{} or ${} of unset variables behind DEFINED.
if (DEFINED ENV{PLUS_TELEGRAM_APP_ID})
    if (NOT "$ENV{PLUS_TELEGRAM_APP_ID}" STREQUAL "")
        set(AUTHORGRAM_API_ID "$ENV{PLUS_TELEGRAM_APP_ID}")
    endif()
endif()
if (DEFINED ENV{PLUS_TELEGRAM_APP_HASH})
    if (NOT "$ENV{PLUS_TELEGRAM_APP_HASH}" STREQUAL "")
        set(AUTHORGRAM_API_HASH "$ENV{PLUS_TELEGRAM_APP_HASH}")
    endif()
endif()
if (DEFINED PLUS_TELEGRAM_APP_ID)
    if (NOT "${PLUS_TELEGRAM_APP_ID}" STREQUAL "")
        set(AUTHORGRAM_API_ID "${PLUS_TELEGRAM_APP_ID}")
    endif()
endif()
if (DEFINED PLUS_TELEGRAM_APP_HASH)
    if (NOT "${PLUS_TELEGRAM_APP_HASH}" STREQUAL "")
        set(AUTHORGRAM_API_HASH "${PLUS_TELEGRAM_APP_HASH}")
    endif()
endif()

# Nested because -Wuninitialized flags $ENV{} of unset variables behind DEFINED.
foreach (authorgram_api_var AUTHORGRAM_API_ID AUTHORGRAM_API_HASH)
    if (DEFINED ENV{${authorgram_api_var}})
        if (NOT "$ENV{${authorgram_api_var}}" STREQUAL "")
            set(${authorgram_api_var} "$ENV{${authorgram_api_var}}")
        endif()
    endif()
endforeach()

if (NOT TDESKTOP_API_TEST
    AND (NOT TDESKTOP_API_ID OR TDESKTOP_API_ID STREQUAL "0" OR AUTHORGRAM_API_FROM_LOCAL)
    AND DEFINED AUTHORGRAM_API_ID)
    if (NOT AUTHORGRAM_API_ID MATCHES "^[1-9][0-9]*$")
        message(FATAL_ERROR "AUTHORGRAM_API_ID must be a positive integer.")
    endif()
    string(LENGTH "${AUTHORGRAM_API_HASH}" authorgram_api_hash_length)
    if (NOT AUTHORGRAM_API_HASH MATCHES "^[0-9a-f]+$"
        OR NOT authorgram_api_hash_length EQUAL 32)
        message(FATAL_ERROR "AUTHORGRAM_API_HASH must be 32 lowercase hex digits.")
    endif()
    set(TDESKTOP_API_ID ${AUTHORGRAM_API_ID} CACHE STRING "Provide 'api_id' for the Telegram API access." FORCE)
    set(TDESKTOP_API_HASH ${AUTHORGRAM_API_HASH} CACHE STRING "Provide 'api_hash' for the Telegram API access." FORCE)
    set(AUTHORGRAM_API_FROM_LOCAL ON CACHE INTERNAL "api_id and api_hash were taken from AUTHORGRAM_API_*.")
    message(STATUS "AuthorGram: using api_id and api_hash from the environment or local credentials file.")
endif()

# AuthorGram updates through GitHub Releases, never Telegram's update channel.
set(DESKTOP_APP_DISABLE_AUTOUPDATE ON CACHE BOOL "Disable autoupdate." FORCE)
set(DESKTOP_APP_DISABLE_CRASH_REPORTS ON CACHE BOOL "Disable crash reports." FORCE)
