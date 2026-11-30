# Build upstream sean-der/libpeer from immutable tarball.
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    include(FetchContent)
    FetchContent_Declare(libpeer_src
        URL https://codeload.github.com/sean-der/libpeer/tar.gz/3c8a8be11ab573e2d5aa75473bb85cbf5902f0ee
        URL_HASH SHA256=b1fb3f0cc2c998def6b2e26ec02d01ad282876762de264b2ab4fead7cbc5868c)
    FetchContent_GetProperties(libpeer_src)
    if(NOT libpeer_src_POPULATED)
        FetchContent_Populate(libpeer_src)
    endif()

    set(peer_src_dir "${libpeer_src_SOURCE_DIR}/src")

    set(peer_pub_inc "${CMAKE_CURRENT_BINARY_DIR}/peer_include")
    file(MAKE_DIRECTORY "${peer_pub_inc}")
    foreach(hdr peer.h peer_connection.h peer_signaling.h)
        configure_file("${peer_src_dir}/${hdr}" "${peer_pub_inc}/${hdr}" COPYONLY)
    endforeach()

    file(GLOB peer_srcs "${peer_src_dir}/*.c")
endif()

idf_component_register(
    SRCS ${peer_srcs}
    INCLUDE_DIRS ${peer_pub_inc}
    PRIV_INCLUDE_DIRS ${peer_src_dir}
    REQUIRES mbedtls srtp json esp_netif
)

if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    target_compile_definitions(${COMPONENT_LIB} PRIVATE
        ESP32
        CONFIG_USE_LWIP=1
        CONFIG_VIDEO_BUFFER_SIZE=1300
        CONFIG_AUDIO_BUFFER_SIZE=8096
        CONFIG_DATA_BUFFER_SIZE=102400
        __BYTE_ORDER=__LITTLE_ENDIAN
        HTTP_DO_NOT_USE_CUSTOM_CONFIG
        MQTT_DO_NOT_USE_CUSTOM_CONFIG
        CONFIG_USE_USRSCTP=0
        DISABLE_PEER_SIGNALING=0)
    target_compile_options(${COMPONENT_LIB} PRIVATE
        -Wno-error=restrict
        -Wno-error=stringop-truncation)
endif()
