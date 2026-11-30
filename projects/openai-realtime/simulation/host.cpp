// SPDX-License-Identifier: MIT
#include "idf-stubs.h"
#include "setup.h"

#include <algorithm>
#include <cassert>
#include <cstring>
#include <fstream>
#include <string>

extern "C" void app_main();
static const char *page_path;
static std::string stored;
static std::string pending;
static httpd_uri_t routes[2];
static bool server_started;
static bool wifi_started;
static bool clock_ready;
static int response_status;
static unsigned wifi_delays;
static bool restarted;

int eh_agent_start() { std::puts("[sim] EspHub agent started"); return ESP_OK; }
int eh_manage_wifi() {
    wifi_started = true;
    std::puts("[sim] EspHub Wi-Fi manager started");
    return ESP_OK;
}
void peer_init() { assert(clock_ready); }
void oai_init_audio_capture() { std::puts("[sim] I2S capture/playback boundary"); }
void oai_init_audio_decoder() { std::puts("[sim] Opus decoder boundary"); }
void oai_webrtc() {
    assert(!server_started && stored == realtime_api_key());
    std::puts("[sim] WebRTC entry reached; network signaling and audio are stubbed");
}

int httpd_start(httpd_handle_t *server, const httpd_config_t *) {
    server_started = true;
    *server = routes;
    return ESP_OK;
}
int httpd_stop(httpd_handle_t) { server_started = false; return ESP_OK; }
int httpd_register_uri_handler(httpd_handle_t, const httpd_uri_t *route) {
    routes[route->method] = *route;
    return ESP_OK;
}
int httpd_resp_set_type(httpd_req_t *, const char *type) {
    assert(std::strcmp(type, "text/html; charset=utf-8") == 0);
    return ESP_OK;
}
int httpd_resp_set_hdr(httpd_req_t *, const char *key, const char *value) {
    assert(std::strcmp(key, "Cache-Control") == 0 && std::strcmp(value, "no-store") == 0);
    return ESP_OK;
}
int httpd_resp_send(httpd_req_t *, const char *body, size_t len) {
    std::ofstream page(page_path, std::ios::binary);
    page.write(body, len);
    assert(page.good());
    return ESP_OK;
}
int httpd_resp_send_err(httpd_req_t *, int code, const char *message) {
    response_status = code;
    std::printf("[sim] HTTP %d %s\n", code, message);
    return ESP_OK;
}
int httpd_resp_sendstr(httpd_req_t *, const char *message) {
    response_status = 200;
    std::printf("[sim] HTTP 200 %s\n", message);
    return ESP_OK;
}
int httpd_req_get_hdr_value_str(httpd_req_t *req, const char *name, char *out, size_t size) {
    assert(size == 2 && std::strcmp(name, "X-Realtime-Setup") == 0);
    if (!req->setup_request) return ESP_FAIL;
    std::strcpy(out, "1");
    return ESP_OK;
}
int httpd_req_recv(httpd_req_t *req, char *dest, size_t len) {
    len = std::min<size_t>(len, 3);
    std::memcpy(dest, req->body + req->offset, len);
    req->offset += len;
    return len;
}
int nvs_open(const char *, int mode, nvs_handle_t *handle) {
    *handle = mode;
    return mode == NVS_READONLY && stored.empty() ? ESP_ERR_NVS_NOT_FOUND : ESP_OK;
}
int nvs_get_str(nvs_handle_t, const char *, char *dest, size_t *size) {
    assert(*size > stored.size());
    std::strcpy(dest, stored.c_str());
    return ESP_OK;
}
int nvs_set_str(nvs_handle_t, const char *, const char *value) {
    pending = value;
    return ESP_OK;
}
int nvs_erase_key(nvs_handle_t, const char *) { pending.clear(); return ESP_OK; }
void esp_restart() { restarted = true; }
int nvs_commit(nvs_handle_t) { stored = pending; return ESP_OK; }
void nvs_close(nvs_handle_t) {}
const char *esp_err_to_name(int) { return "stub"; }
esp_netif_t *esp_netif_get_handle_from_ifkey(const char *key) {
    assert(wifi_started && std::strcmp(key, "WIFI_STA_DEF") == 0);
    static esp_netif_t sta;
    return &sta;
}
int esp_netif_get_ip_info(esp_netif_t *, esp_netif_ip_info_t *ip) {
    ip->ip.addr = wifi_delays > 0;
    return ESP_OK;
}
int esp_netif_sntp_init(const esp_sntp_config_t *) { return ESP_OK; }
int esp_netif_sntp_sync_wait(int) {
    clock_ready = true;
    std::puts("[sim] SNTP synchronized");
    return ESP_OK;
}
void vTaskDelay(int) {
    if (!server_started) {
        ++wifi_delays;
        return;
    }
    httpd_req_t get{};
    ESP_ERROR_CHECK(routes[HTTP_GET].handler(&get));
    httpd_req_t cross_site{10, "sk-fixture", 0, false};
    ESP_ERROR_CHECK(routes[HTTP_POST].handler(&cross_site));
    assert(response_status == 400 && stored.empty());
    httpd_req_t bad{7, "invalid", 0, true};
    ESP_ERROR_CHECK(routes[HTTP_POST].handler(&bad));
    assert(response_status == 400 && stored.empty());
    httpd_req_t valid{10, "sk-fixture", 0, true};
    ESP_ERROR_CHECK(routes[HTTP_POST].handler(&valid));
    assert(response_status == 200 && stored == "sk-fixture");
}

int main(int argc, char **argv) {
    assert(argc == 2);
    page_path = argv[1];
    app_main();
    std::puts("[sim] Reboot with saved key");
    wifi_started = false;
    clock_ready = false;
    wifi_delays = 0;
    response_status = 0;
    app_main();
    assert(response_status == 0);
    realtime_reject_api_key();
    assert(stored.empty() && restarted);
    std::puts("[sim] PASS: startup, embedded page, key validation and persistence");
}
