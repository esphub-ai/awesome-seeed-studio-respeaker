include(FetchContent)
FetchContent_Declare(xiaozhi
    URL https://codeload.github.com/Seeed-Projects/reSpeaker_xiaozhi_2.4/tar.gz/0e6872a2bed01b0eecfe7ed18be6c8108fae70e8
    URL_HASH SHA256=cba16a4dd955a85208b3b34da8144f59dedc45230614f9f14d671731dfbea0a7
    PATCH_COMMAND git apply --no-index --whitespace=nowarn "${CMAKE_CURRENT_LIST_DIR}/esphub.patch")
FetchContent_Declare(xiaozhi_wifi
    URL https://codeload.github.com/78/esp-wifi-connect/tar.gz/c24b97c194e6b4a1d7be0237b3c28980661cac1e
    URL_HASH SHA256=a3fc7d2f4e33b31a56daa4ccfb5b87e69753421ad5eb07817933f788fa76c33e
    SOURCE_DIR "${CMAKE_BINARY_DIR}/xiaozhi_wifi"
    PATCH_COMMAND git apply --no-index --whitespace=nowarn "${CMAKE_CURRENT_LIST_DIR}/wifi-esphub.patch")

foreach(dependency xiaozhi xiaozhi_wifi)
    FetchContent_GetProperties(${dependency})
    if(NOT ${dependency}_POPULATED)
        FetchContent_Populate(${dependency})
    endif()
endforeach()

# Give the upstream main component a distinct IDF component name.
set(xiaozhi_component "${xiaozhi_SOURCE_DIR}/xiaozhi")
if(NOT EXISTS "${xiaozhi_component}")
    execute_process(COMMAND "${CMAKE_COMMAND}" -E create_symlink main "${xiaozhi_component}"
        RESULT_VARIABLE link_result)
    if(NOT link_result EQUAL 0)
        message(FATAL_ERROR "Could not link the XiaoZhi component")
    endif()
endif()
list(APPEND EXTRA_COMPONENT_DIRS "${xiaozhi_component}" "${xiaozhi_wifi_SOURCE_DIR}")
