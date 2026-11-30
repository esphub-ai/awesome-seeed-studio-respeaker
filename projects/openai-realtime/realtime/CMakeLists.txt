if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    include(FetchContent)
    FetchContent_Declare(realtime_src
        URL https://codeload.github.com/Sean-Der/realtimeai-embedded-respeaker-lite/tar.gz/9185b2058941c9cc1d5f6bc3e70e5cc2f23a2763
        URL_HASH SHA256=1ed2cb15ec4b2674e7643401e93f64339b993233084e10531e7a08a9f4732e9f
        PATCH_COMMAND git apply --no-index --whitespace=nowarn "${CMAKE_CURRENT_LIST_DIR}/esphub.patch")
    FetchContent_GetProperties(realtime_src)
    if(NOT realtime_src_POPULATED)
        FetchContent_Populate(realtime_src)
    endif()

    set(src "${realtime_src_SOURCE_DIR}/src")
    set(upstream_sources "${src}/main.cpp" "${src}/webrtc.cpp" "${src}/http.cpp" "${src}/media.cpp")
    set_source_files_properties("${src}/main.cpp" PROPERTIES
        COMPILE_DEFINITIONS "app_main=respeaker_realtime_main")
endif()

idf_component_register(
    SRCS "setup.cpp" ${upstream_sources}
    EMBED_TXTFILES "index.html"
    PRIV_INCLUDE_DIRS "."
    PRIV_REQUIRES driver esp_wifi esp_netif esp_event nvs_flash peer esp_psram
        esp-libopus esp_http_client esp_http_server mbedtls lwip
)

if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-missing-field-initializers)
endif()
