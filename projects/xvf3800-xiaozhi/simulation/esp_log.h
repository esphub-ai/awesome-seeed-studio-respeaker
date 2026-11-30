#pragma once
#include <cstdio>

#define SIM_LOG(level, tag, ...) do { \
    std::printf("%s (%s) ", level, tag); \
    std::printf(__VA_ARGS__); \
    std::puts(""); \
} while (0)
#define ESP_LOGI(tag, ...) SIM_LOG("I", tag, __VA_ARGS__)
#define ESP_LOGW(tag, ...) SIM_LOG("W", tag, __VA_ARGS__)
#define ESP_LOGE(tag, ...) SIM_LOG("E", tag, __VA_ARGS__)
