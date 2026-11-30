#pragma once

#include <cstdio>
#include <cstdlib>
#include <cstddef>
#include <cstdint>

using esp_err_t = int;
constexpr int ESP_OK = 0, ESP_FAIL = -1, ESP_ERR_NVS_NOT_FOUND = 1;
constexpr int NVS_READONLY = 0, NVS_READWRITE = 1;
constexpr int HTTP_GET = 0, HTTP_POST = 1;
constexpr int HTTPD_400_BAD_REQUEST = 400, HTTPD_500_INTERNAL_SERVER_ERROR = 500;
using nvs_handle_t = int;
using httpd_handle_t = void *;
struct httpd_config_t {};
struct httpd_req_t { size_t content_len; const char *body; size_t offset; bool setup_request; };
struct httpd_uri_t { const char *uri; int method; esp_err_t (*handler)(httpd_req_t *); };
struct esp_netif_t {};
struct esp_netif_ip_info_t { struct { unsigned addr; } ip; };
struct esp_sntp_config_t {};
struct PeerConnection {};

#define ESP_ERROR_CHECK(x) do { if ((x) != ESP_OK) std::abort(); } while (0)
#define ESP_LOGI(tag, ...) do { std::printf("I (%s) ", tag); std::printf(__VA_ARGS__); std::puts(""); } while (0)
#define ESP_LOGW ESP_LOGI
#define ESP_LOGE ESP_LOGI
#define IPSTR "%s"
#define IP2STR(ip) "192.0.2.2"
#define HTTPD_DEFAULT_CONFIG() httpd_config_t{}
#define ESP_NETIF_SNTP_DEFAULT_CONFIG(server) esp_sntp_config_t{}
#define pdMS_TO_TICKS(ms) (ms)

int eh_agent_start();
int eh_manage_wifi();
void peer_init();
int httpd_start(httpd_handle_t *, const httpd_config_t *);
int httpd_stop(httpd_handle_t);
int httpd_register_uri_handler(httpd_handle_t, const httpd_uri_t *);
int httpd_resp_set_type(httpd_req_t *, const char *);
int httpd_resp_set_hdr(httpd_req_t *, const char *, const char *);
int httpd_resp_send(httpd_req_t *, const char *, size_t);
int httpd_resp_send_err(httpd_req_t *, int, const char *);
int httpd_resp_sendstr(httpd_req_t *, const char *);
int httpd_req_get_hdr_value_str(httpd_req_t *, const char *, char *, size_t);
int httpd_req_recv(httpd_req_t *, char *, size_t);
int nvs_open(const char *, int, nvs_handle_t *);
int nvs_get_str(nvs_handle_t, const char *, char *, size_t *);
int nvs_set_str(nvs_handle_t, const char *, const char *);
int nvs_erase_key(nvs_handle_t, const char *);
int nvs_commit(nvs_handle_t);
void nvs_close(nvs_handle_t);
const char *esp_err_to_name(int);
esp_netif_t *esp_netif_get_handle_from_ifkey(const char *);
int esp_netif_get_ip_info(esp_netif_t *, esp_netif_ip_info_t *);
int esp_netif_sntp_init(const esp_sntp_config_t *);
int esp_netif_sntp_sync_wait(int);
void esp_restart();
void vTaskDelay(int);
