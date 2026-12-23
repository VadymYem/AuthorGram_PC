# AuthorGram Desktop extension integration.
# Public repository compiles only the open stub unless the private
# extension module overlay (SourceFiles/authorgram/ext/authorgram_ext.cmake) is present.

set(authorgram_base_sources
    authorgram/ag_voice_providers.cpp
)

if (EXISTS "${src_loc}/authorgram/ext/authorgram_ext.cmake")
    message(STATUS "AuthorGram: building with official private extension module.")
    include("${src_loc}/authorgram/ext/authorgram_ext.cmake")
    set(authorgram_app_sources
        ${authorgram_base_sources}
        authorgram/ag_analytics.cpp
        authorgram/ag_badge_sync.cpp
        authorgram/ag_badges_ui.cpp
        authorgram/ag_bookmarks_ui.cpp
        authorgram/ag_crypto_media.cpp
        authorgram/ag_crypto_ui.cpp
        authorgram/ag_feed_channels_box.cpp
        authorgram/ag_feed_model.cpp
        authorgram/ag_feed_ui.cpp
        authorgram/ag_glass_ui.cpp
        authorgram/ag_lyrics_ui.cpp
        authorgram/ag_popup_menu.cpp
        authorgram/ag_support_ui.cpp
        authorgram/ag_virustotal_ui.cpp
        authorgram/ag_voice_store.cpp
        ${authorgram_ext_sources}
        ${authorgram_ext_app_sources}
    )
    set(authorgram_test_sources ${authorgram_base_sources} ${authorgram_ext_sources})
    set(authorgram_has_private_ext 1)
else()
    message(STATUS "AuthorGram: public open build (extension stub active).")
    set(authorgram_app_sources
        ${authorgram_base_sources}
        authorgram/ag_analytics.cpp
        authorgram/ag_badge_sync.cpp
        authorgram/ag_badges_ui.cpp
        authorgram/ag_bookmarks_ui.cpp
        authorgram/ag_crypto_media.cpp
        authorgram/ag_crypto_ui.cpp
        authorgram/ag_feed_channels_box.cpp
        authorgram/ag_feed_model.cpp
        authorgram/ag_feed_ui.cpp
        authorgram/ag_glass_ui.cpp
        authorgram/ag_lyrics_ui.cpp
        authorgram/ag_popup_menu.cpp
        authorgram/ag_support_ui.cpp
        authorgram/ag_virustotal_ui.cpp
        authorgram/ag_voice_store.cpp
        authorgram/ext_host_stub.cpp
        authorgram/ext_ui_hooks_stub.cpp
        authorgram/spy_hooks_stub.cpp
    )
    set(authorgram_test_sources ${authorgram_base_sources} authorgram/ext_host_stub.cpp)
    set(authorgram_has_private_ext 0)
endif()

if (TARGET Telegram)
    nice_target_sources(Telegram ${src_loc} PRIVATE ${authorgram_app_sources})
    if (authorgram_has_private_ext)
        target_compile_definitions(Telegram PRIVATE AG_HAS_PRIVATE_EXT=1)
        if (AG_OFFICIAL_BUILD)
            target_compile_definitions(Telegram PRIVATE AG_OFFICIAL_BUILD=1)
        endif()
    endif()
endif()

if (TARGET test_authorgram)
    nice_target_sources(test_authorgram ${src_loc} PRIVATE ${authorgram_test_sources})
    if (authorgram_has_private_ext)
        target_compile_definitions(test_authorgram PRIVATE AG_HAS_PRIVATE_EXT=1)
    endif()
endif()
