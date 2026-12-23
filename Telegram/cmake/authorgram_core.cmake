set(authorgram_sources
    authorgram/chats/folder_icons.cpp
    authorgram/chats/list_tools.cpp
    authorgram/chats/layout.cpp
    authorgram/chats/list_refresher.cpp
    authorgram/chats/promotions.cpp
    authorgram/compose/buttons.cpp
    authorgram/compose/confirm.cpp
    authorgram/compose/format_toolbar.cpp
    authorgram/compose/forward_options.cpp
    authorgram/compose/mention.cpp
    authorgram/compose/mention_query.cpp
    authorgram/compose/placeholder.cpp
    authorgram/compose/spacing.cpp
    authorgram/compose/text.cpp
    authorgram/compose/text_replacements.cpp
    authorgram/compose/link_inline_bots.cpp
    authorgram/compose/inline_bot.cpp
    authorgram/compose/validators.cpp
    authorgram/app/language.cpp
    authorgram/core/exchange.cpp
    authorgram/core/patterns.cpp
    authorgram/core/id_list.cpp
    authorgram/app/native_settings.cpp
    authorgram/adapters/tdesktop/native_settings.cpp
    authorgram/app/options.cpp
    authorgram/adapters/tdesktop/prefs.cpp
    authorgram/schema/codec.cpp
    authorgram/features/presets/model/catalog.cpp
    authorgram/features/quiet_hours/model/schedule.cpp
    authorgram/features/keyword_alerts/model/keywords.cpp
    authorgram/features/notifications/review.cpp
    authorgram/features/send_translation/model/languages.cpp
    authorgram/features/cleanup/model/candidates.cpp
    authorgram/features/online/model/presence.cpp
    authorgram/features/updates/model/manifest.cpp
    authorgram/features/updates/model/version.cpp
    authorgram/features/regdate/model/estimate.cpp
    authorgram/features/stories/model/post.cpp
    authorgram/adapters/openssl/aes_gcm_cipher.cpp
    authorgram/features/instant_view/hooks.cpp
    authorgram/features/instant_view/translation.cpp
    authorgram/features/inspector/box.cpp
    authorgram/features/inspector/dump.cpp
    authorgram/features/inspector/menu.cpp
    authorgram/features/inspector/model/facts.cpp
    authorgram/features/inspector/model/render.cpp
    authorgram/features/inspector/model/tl_tree.cpp
    authorgram/features/inspector/sources.cpp
    authorgram/app/inspector.cpp
    authorgram/app/lifecycle.cpp
    authorgram/app/main_menu.cpp
    authorgram/app/message_menu.cpp
    authorgram/app/compose_field.cpp
    authorgram/app/channel_prompt.cpp
    authorgram/app/modules.cpp
    authorgram/app/peer_menu.cpp
    authorgram/chats/recent_tracking.cpp
    authorgram/app/shortcuts.cpp
    authorgram/app/sticker_set_menu.cpp
    authorgram/app/streamer_menu.cpp
    authorgram/app/user_lookup.cpp
    authorgram/features/online/hooks.cpp
    authorgram/features/online/status.cpp
    authorgram/app/online_menu.cpp
    authorgram/app/tray_menu.cpp
    authorgram/features/updates/checker.cpp
    authorgram/features/updates/install_target.cpp
    authorgram/features/updates/updater.cpp
    authorgram/features/stories/audience.cpp
    authorgram/features/stories/canvas.cpp
    authorgram/features/stories/common.cpp
    authorgram/features/stories/composer.cpp
    authorgram/features/stories/editor.cpp
    authorgram/features/stories/hooks.cpp
    authorgram/features/stories/publisher.cpp
    authorgram/display/icon_tile.cpp
    authorgram/display/json_files.cpp
    authorgram/display/peer_id.cpp
    authorgram/display/reorder_row.cpp
    authorgram/display/text_entities.cpp
    authorgram/display/view_refresher.cpp
    authorgram/interface/fonts.cpp
    authorgram/interface/main_menu.cpp
    authorgram/interface/app_icon.cpp
    authorgram/interface/main_menu_model.cpp
    authorgram/interface/notifications.cpp
    authorgram/interface/punctuation.cpp
    authorgram/interface/text.cpp
    authorgram/interface/reply_colors.cpp
    authorgram/interface/global_shortcut.cpp
    authorgram/chats/startup_folder.cpp
    authorgram/chats/sort.cpp
    authorgram/chats/validators.cpp
    authorgram/chats/recent.cpp
    authorgram/chats/reading_positions.cpp
    authorgram/chats/quick_actions.cpp
    authorgram/chats/chat_cache.cpp
    authorgram/chats/local_pins.cpp
    authorgram/chats/reading_tracking.cpp
    authorgram/chats/managed_folders.cpp
    authorgram/chats/shown_filters.cpp
    authorgram/chats/shown_order.cpp
    authorgram/interface/roundness.cpp
    authorgram/settings/fonts.cpp
    authorgram/settings/interface.cpp
    authorgram/settings/restart.cpp
    authorgram/settings/rows.cpp
    authorgram/privacy/auto_demo.cpp
    authorgram/privacy/screenshot_protection.cpp
    authorgram/privacy/login_token.cpp
    authorgram/privacy/qr_decode.cpp
    authorgram/privacy/qr_scan.cpp
    authorgram/features/jump/box.cpp
    authorgram/features/jump/model/target.cpp
    authorgram/features/purge/box.cpp
    authorgram/features/purge/gateway.cpp
    authorgram/features/purge/model/job.cpp
    authorgram/features/purge/model/plan.cpp
    authorgram/admin/unblock_all.cpp
    authorgram/admin/upgrade.cpp
    authorgram/admin/shortcuts.cpp
    authorgram/privacy/recorders.cpp
    authorgram/privacy/recorders_platform.cpp
    authorgram/menu/actions.cpp
    authorgram/menu/contributors.cpp
    authorgram/menu/batch.cpp
    authorgram/menu/rating.cpp
    authorgram/menu/media.cpp
    authorgram/menu/buttons.cpp
    authorgram/messages/markdown_menu.cpp
    authorgram/menu/details.cpp
    authorgram/menu/model.cpp
    authorgram/menu/forward.cpp
    authorgram/menu/repeat.cpp
    authorgram/menu/reminder.cpp
    authorgram/menu/selection.cpp
    authorgram/media/sticker_catalog.cpp
    authorgram/media/sticker_catalog_rules.cpp
    authorgram/media/chat_downloads.cpp
    authorgram/media/download_names.cpp
    authorgram/media/force_preview.cpp
    authorgram/media/sticker_rounding.cpp
    authorgram/media/cache.cpp
    authorgram/media/media_convert.cpp
    authorgram/media/downloads.cpp
    authorgram/media/download_queue.cpp
    authorgram/media/queue_menu.cpp
    authorgram/media/player.cpp
    authorgram/media/voice_denoise.cpp
    authorgram/messages/format.cpp
    authorgram/messages/markdown.cpp
    authorgram/messages/content.cpp
    authorgram/messages/dates.cpp
    authorgram/messages/persian_calendar.cpp
    authorgram/messages/selection_limit.cpp
    authorgram/messages/double_click.cpp
    authorgram/messages/badges.cpp
    authorgram/messages/effects.cpp
    authorgram/messages/reactions.cpp
    authorgram/messages/chinese.cpp
    authorgram/messages/reading.cpp
    authorgram/messages/reading_menu.cpp
    authorgram/messages/chinese_warmup.cpp
    authorgram/tests/menu_scenario.cpp
    authorgram/filters/model.cpp
    authorgram/filters/hidden_messages.cpp
    authorgram/filters/reveal.cpp
    authorgram/filters/view.cpp
    authorgram/filters/settings.cpp
    authorgram/filters/subscription.cpp
    authorgram/filters/hide_message_menu.cpp
    authorgram/filters/menu.cpp
    authorgram/links/clipboard.cpp
    authorgram/links/model.cpp
    authorgram/links/open.cpp
    authorgram/links/settings.cpp
    authorgram/snapshot/rules.cpp
    authorgram/snapshot/snapshot.cpp
    authorgram/privacy/profile.cpp
    authorgram/privacy/sessions.cpp
    authorgram/privacy/bot_login.cpp
    authorgram/privacy/network.cpp
    authorgram/privacy/hidden.cpp
    authorgram/privacy/alias.cpp
    authorgram/privacy/alias_model.cpp
    authorgram/privacy/alias_rules.cpp
    authorgram/settings/about.cpp
    authorgram/settings/home.cpp
    authorgram/settings/licenses.cpp
    authorgram/settings/lock.cpp
    authorgram/settings/rules.cpp
    authorgram/settings/chats.cpp
    authorgram/settings/compose.cpp
    authorgram/settings/cloud_backup.cpp
    authorgram/settings/ayu_migration.cpp
    authorgram/settings/config.cpp
    authorgram/settings/exchange_preview.cpp
    authorgram/settings/presets.cpp
    authorgram/settings/quiet_hours.cpp
    authorgram/settings/keyword_alerts.cpp
    authorgram/settings/send_translations.cpp
    authorgram/settings/home_cover.cpp
    authorgram/settings/media.cpp
    authorgram/settings/menu.cpp
    authorgram/settings/privacy.cpp
    authorgram/settings/messages.cpp
    authorgram/settings/service_editor.cpp
    authorgram/settings/services.cpp
    authorgram/settings/services_network.cpp
    authorgram/services/credentials.cpp
    authorgram/services/model.cpp
    authorgram/services/translation_protocol.cpp
    authorgram/services/store.cpp
    authorgram/adapters/qtnetwork/manager.cpp
    authorgram/services/request.cpp
    authorgram/services/translation.cpp
    authorgram/services/web_apps.cpp
    authorgram/links/preview.cpp
    authorgram/services/translation_context.cpp
    authorgram/services/draft_translation.cpp
    authorgram/services/send_translation.cpp
    authorgram/services/auto_transcription.cpp
    authorgram/chats/chat_settings.cpp
    authorgram/privacy/alias_row.cpp
    authorgram/media/bulk_download.cpp
    authorgram/chats/cleanup.cpp
    authorgram/services/summary.cpp
    authorgram/services/summary_protocol.cpp
    authorgram/network/dc_status.cpp
    authorgram/network/doh.cpp
    authorgram/network/proxy_import.cpp
    authorgram/network/proxy_order.cpp
    authorgram/network/proxy_notes.cpp
    authorgram/network/proxy_note.cpp
    authorgram/network/proxy_subscription.cpp
    authorgram/network/proxy_tools.cpp
    authorgram/network/transfer.cpp
    authorgram/network/vpn_proxy.cpp
    authorgram/network/vpn_rules.cpp
    authorgram/services/transcription.cpp
    authorgram/services/system_ai.cpp
)

include(${CMAKE_CURRENT_LIST_DIR}/../SourceFiles/authorgram/schema/gen/sources.cmake)
list(APPEND authorgram_sources
    ${authorgram_generated_sources}
    ${authorgram_generated_hook_sources}
)

if (WIN32)
    list(APPEND authorgram_sources authorgram/adapters/credentials/wincred.cpp)
elseif (APPLE)
    list(APPEND authorgram_sources authorgram/adapters/credentials/keychain.cpp)
else()
    list(APPEND authorgram_sources authorgram/adapters/credentials/local_file.cpp)
endif()

if (authorgram_sources)
    nice_target_sources(Telegram ${src_loc} PRIVATE ${authorgram_sources})
endif()

if (APPLE AND NOT DESKTOP_APP_DISABLE_SWIFT6)
    enable_language(Swift)
    set_target_properties(Telegram PROPERTIES LINKER_LANGUAGE CXX)
    set(authorgram_swift_deployment "${CMAKE_OSX_DEPLOYMENT_TARGET}")
    if (NOT authorgram_swift_deployment OR authorgram_swift_deployment VERSION_LESS 11.0)
        set(authorgram_swift_deployment 11.0)
    endif()
    if (NOT CMAKE_GENERATOR STREQUAL "Xcode")
        set(authorgram_swift_arch "${CMAKE_OSX_ARCHITECTURES}")
        if (NOT authorgram_swift_arch)
            set(authorgram_swift_arch "${CMAKE_SYSTEM_PROCESSOR}")
        endif()
        list(LENGTH authorgram_swift_arch authorgram_swift_arch_count)
        if (NOT authorgram_swift_arch_count EQUAL 1)
            message(FATAL_ERROR "Use Xcode for a universal Swift build, or select one CMAKE_OSX_ARCHITECTURES value.")
        endif()
    endif()
    function(authorgram_configure_swift_target target_name)
        if (CMAKE_GENERATOR STREQUAL "Xcode")
            set_target_properties(${target_name} PROPERTIES
                XCODE_ATTRIBUTE_MACOSX_DEPLOYMENT_TARGET "${authorgram_swift_deployment}")
        else()
            target_compile_options(${target_name} PRIVATE
                "-target" "${authorgram_swift_arch}-apple-macos${authorgram_swift_deployment}")
        endif()
    endfunction()
    authorgram_configure_swift_target(lib_translate)
    find_library(AUTHORGRAM_FOUNDATION_MODELS FoundationModels)
    if (AUTHORGRAM_FOUNDATION_MODELS)
        add_library(authorgram_system_ai STATIC
            ${src_loc}/authorgram/services/system_ai.swift)
        set_target_properties(authorgram_system_ai PROPERTIES
            Swift_LANGUAGE_VERSION 6
            Swift_COMPILATION_MODE wholemodule)
        authorgram_configure_swift_target(authorgram_system_ai)
        target_link_options(authorgram_system_ai INTERFACE
            "SHELL:-weak_framework FoundationModels")
        target_link_libraries(Telegram PRIVATE authorgram_system_ai)
        target_compile_definitions(Telegram PRIVATE AUTHORGRAM_SYSTEM_AI)
    endif()
endif()

nice_target_sources(Telegram ${res_loc} PRIVATE qrc/authorgram.qrc qrc/authorgram_opencc.qrc)

file(GLOB authorgram_lang_files CONFIGURE_DEPENDS ${res_loc}/langs/authorgram/*.strings)
list(FILTER authorgram_lang_files EXCLUDE REGEX "/authorgram\\.strings$")
list(SORT authorgram_lang_files)
set(authorgram_langs_entries "")
foreach (authorgram_lang_file ${authorgram_lang_files})
    get_filename_component(authorgram_lang_name ${authorgram_lang_file} NAME)
    string(APPEND authorgram_langs_entries
        "    <file alias=\"${authorgram_lang_name}\">${authorgram_lang_file}</file>\n")
endforeach()
set(authorgram_langs_qrc ${CMAKE_CURRENT_BINARY_DIR}/authorgram_langs.qrc)
set(authorgram_langs_new "<RCC>\n  <qresource prefix=\"/langs/authorgram\">\n${authorgram_langs_entries}  </qresource>\n</RCC>\n")
set(authorgram_langs_old "")
if (EXISTS "${authorgram_langs_qrc}")
    file(READ "${authorgram_langs_qrc}" authorgram_langs_old)
endif()
if (NOT "${authorgram_langs_new}" STREQUAL "${authorgram_langs_old}")
    file(WRITE "${authorgram_langs_qrc}" "${authorgram_langs_new}")
endif()
set_source_files_properties("${authorgram_langs_qrc}" PROPERTIES
    QRC_GENERATED_FROM "${authorgram_lang_files}")
nice_target_sources(Telegram ${CMAKE_CURRENT_BINARY_DIR} PRIVATE authorgram_langs.qrc)

option(AUTHORGRAM_USE_SYSTEM_OPENCC "Link the system OpenCC instead of the bundled submodule." OFF)
if (AUTHORGRAM_USE_SYSTEM_OPENCC)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(AUTHORGRAM_OPENCC REQUIRED IMPORTED_TARGET opencc)
    add_library(authorgram_opencc_system INTERFACE)
    target_link_libraries(authorgram_opencc_system INTERFACE PkgConfig::AUTHORGRAM_OPENCC)
    add_library(AuthorGram::OpenCC ALIAS authorgram_opencc_system)
else()
    include(${CMAKE_CURRENT_LIST_DIR}/authorgram_opencc.cmake)
endif()
target_link_libraries(Telegram PRIVATE AuthorGram::OpenCC)

include(${CMAKE_CURRENT_LIST_DIR}/authorgram_quirc.cmake)
target_link_libraries(Telegram PRIVATE AuthorGram::Quirc)

if (TARGET desktop-app::external_rnnoise)
    target_link_libraries(Telegram PRIVATE desktop-app::external_rnnoise)
    target_compile_definitions(Telegram PRIVATE AUTHORGRAM_HAVE_RNNOISE)
endif()

set(AUTHORGRAM_BUILD_PACKAGE "" CACHE STRING
    "Release asset kind of a packaged build published on GitHub: flatpak, snap, pacman, portable or deb")
if (NOT AUTHORGRAM_BUILD_PACKAGE MATCHES "^(flatpak|snap|pacman|portable|deb)?$")
    message(FATAL_ERROR "AUTHORGRAM_BUILD_PACKAGE must be empty, flatpak, snap, pacman, portable or deb.")
endif()
if (DESKTOP_APP_USE_PACKAGED AND AUTHORGRAM_BUILD_PACKAGE STREQUAL "")
    target_compile_definitions(Telegram PRIVATE AUTHORGRAM_SYSTEM_PACKAGE)
endif()

set(AUTHORGRAM_BUILD_CHANNEL "" CACHE STRING
    "Release channel of a published build: nightly or release")
set(AUTHORGRAM_BUILD_COMMIT "" CACHE STRING
    "Full hash of the commit a published build is made from")
set(AUTHORGRAM_BUILD_NUMBER "0" CACHE STRING
    "Monotonic build number of a published build")
string(LENGTH "${AUTHORGRAM_BUILD_COMMIT}" authorgram_commit_length)
if (NOT AUTHORGRAM_BUILD_CHANNEL MATCHES "^(nightly|release)?$")
    message(FATAL_ERROR "AUTHORGRAM_BUILD_CHANNEL must be empty, nightly or release.")
elseif (NOT AUTHORGRAM_BUILD_COMMIT MATCHES "^[0-9a-f]*$"
    OR NOT authorgram_commit_length MATCHES "^(0|40)$")
    message(FATAL_ERROR "AUTHORGRAM_BUILD_COMMIT must be empty or a full commit hash.")
elseif (NOT AUTHORGRAM_BUILD_NUMBER MATCHES "^[0-9]*$")
    message(FATAL_ERROR "AUTHORGRAM_BUILD_NUMBER must be empty or digits.")
endif()
# The values live in one generated source, so a new commit recompiles nothing else.
file(CONFIGURE
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/authorgram_build_info.cpp
    CONTENT [[#include "authorgram/core/build_info.h"

namespace AuthorGram {

const char kBuildChannel[] = "@AUTHORGRAM_BUILD_CHANNEL@";
const char kBuildCommit[] = "@AUTHORGRAM_BUILD_COMMIT@";
const char kBuildPackage[] = "@AUTHORGRAM_BUILD_PACKAGE@";
const char kBuildNumber[] = "@AUTHORGRAM_BUILD_NUMBER@";

} // namespace AuthorGram
]]
    @ONLY)
target_sources(Telegram PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/authorgram_build_info.cpp)

if (WIN32)
    target_link_libraries(Telegram PRIVATE Dnsapi)
endif()

if (DESKTOP_APP_TEST_APPS)
    add_executable(test_authorgram)
    init_target(test_authorgram "(tests)")

    include(cmake/authorgram_tests.cmake)
    nice_target_sources(test_authorgram ${src_loc} PRIVATE ${authorgram_test_sources})

    target_include_directories(test_authorgram PRIVATE
        ${src_loc}
        ${CMAKE_CURRENT_SOURCE_DIR}/lib_ui
        ${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/doctest)

    target_link_libraries(test_authorgram PRIVATE
        desktop-app::lib_base
        desktop-app::lib_crl
        desktop-app::external_openssl
        desktop-app::external_qt
        desktop-app::external_qr_code_generator
        AuthorGram::OpenCC
        AuthorGram::Quirc
    )

    target_compile_definitions(test_authorgram PRIVATE
        AUTHORGRAM_LANG_SOURCE_DIR="${res_loc}/langs"
        AUTHORGRAM_OPENCC_DICTIONARY_DIR="${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/OpenCC/data/dictionary"
        AUTHORGRAM_REGDATE_POINTS="${res_loc}/authorgram/regdate_points.json"
        AUTHORGRAM_PRESETS_DIR="${res_loc}/authorgram/presets"
        AUTHORGRAM_RELEASE_FIXTURE="${CMAKE_CURRENT_SOURCE_DIR}/../tools/authorgram/tests/fixtures/release_manifest.json"
    )

    set_target_properties(test_authorgram PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/authorgram-tests/$<CONFIG>"
    )
endif()
