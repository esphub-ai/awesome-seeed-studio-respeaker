// SPDX-License-Identifier: MIT
#include "setup.h"

#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_netif_sntp.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs.h"

#include <cstring>

extern const char page_start[] asm("_binary_index_html_start");
extern const char page_end[] asm("_binary_index_html_end");

static const char *TAG = "realtime_setup";
static char api_key[realtime_api_key_capacity];

static esp_err_t load_key()
{
    nvs_handle_t nvs;
    esp_err_t err = nvs_open("realtime", NVS_READONLY, &nvs);
    if (err == ESP_OK) {
        size_t size = sizeof(api_key);
        err = nvs_get_str(nvs, "api_key", api_key, &size);
        nvs_close(nvs);
    }
    return err;
}

static esp_err_t serve_page(httpd_req_t *req)
{
    httpd_resp_set_type(req, "text/html; charset=utf-8");
    httpd_resp_set_hdr(req, "Cache-Control", "no-store");
    return httpd_resp_send(req, page_start, page_end - page_start - 1);
}

static esp_err_t save_key(httpd_req_t *req)
{
    char request_marker[2];
    if (httpd_req_get_hdr_value_str(req, "X-Realtime-Setup", request_marker,
                                   sizeof(request_marker)) != ESP_OK ||
        std::strcmp(request_marker, "1") != 0) {
        return httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "Open the setup page to submit a key");
    }

    char key[realtime_api_key_capacity] = {};
    const size_t size = req->content_len;
    if (size < 4 || size >= sizeof(key)) {
        return httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "Invalid API key length");
    }
    for (size_t offset = 0; offset < size;) {
        const int received = httpd_req_recv(req, key + offset, size - offset);
        if (received <= 0) {
            return ESP_FAIL;
        }
        offset += received;
    }
    if (std::strncmp(key, "sk-", 3) != 0 ||
        std::strspn(key, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_") != size) {
        return httpd_resp_send_err(req, HTTPD_400_BAD_REQUEST, "Invalid API key format");
    }

    nvs_handle_t nvs;
    esp_err_t err = nvs_open("realtime", NVS_READWRITE, &nvs);
    if (err == ESP_OK) {
        err = nvs_set_str(nvs, "api_key", key);
        if (err == ESP_OK) {
            err = nvs_commit(nvs);
        }
        nvs_close(nvs);
    }
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Could not save API key: %s", esp_err_to_name(err));
        return httpd_resp_send_err(req, HTTPD_500_INTERNAL_SERVER_ERROR, "Could not save API key");
    }
    return httpd_resp_sendstr(req, "API key saved. Starting OpenAI Realtime.");
}

void realtime_prepare()
{
    ESP_LOGI(TAG, "Waiting for EspHub Wi-Fi");
    esp_netif_t *sta = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
    esp_netif_ip_info_t ip = {};
    while (!sta || esp_netif_get_ip_info(sta, &ip) != ESP_OK || !ip.ip.addr) {
        vTaskDelay(pdMS_TO_TICKS(250));
        sta = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
    }

    esp_err_t err = load_key();
    if (err == ESP_ERR_NVS_NOT_FOUND) {
        httpd_handle_t server = nullptr;
        httpd_config_t config = HTTPD_DEFAULT_CONFIG();
        ESP_ERROR_CHECK(httpd_start(&server, &config));
        const httpd_uri_t page = {.uri = "/", .method = HTTP_GET, .handler = serve_page};
        const httpd_uri_t save = {.uri = "/api-key", .method = HTTP_POST, .handler = save_key};
        ESP_ERROR_CHECK(httpd_register_uri_handler(server, &page));
        ESP_ERROR_CHECK(httpd_register_uri_handler(server, &save));
        ESP_LOGI(TAG, "Open http://" IPSTR " to configure the API key", IP2STR(&ip.ip));
        do {
            vTaskDelay(pdMS_TO_TICKS(500));
            err = load_key();
        } while (err == ESP_ERR_NVS_NOT_FOUND);
        ESP_ERROR_CHECK(httpd_stop(server));
    }
    ESP_ERROR_CHECK(err);

    esp_sntp_config_t sntp = ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
    ESP_ERROR_CHECK(esp_netif_sntp_init(&sntp));
    ESP_LOGI(TAG, "Waiting for clock synchronization before HTTPS");
    while (esp_netif_sntp_sync_wait(pdMS_TO_TICKS(15000)) != ESP_OK) {
        ESP_LOGW(TAG, "Clock not synchronized yet");
    }
    ESP_LOGI(TAG, "Starting OpenAI Realtime");
}

const char *realtime_api_key()
{
    return api_key;
}

void realtime_reject_api_key()
{
    nvs_handle_t nvs;
    esp_err_t err = nvs_open("realtime", NVS_READWRITE, &nvs);
    if (err == ESP_OK) {
        err = nvs_erase_key(nvs, "api_key");
        if (err == ESP_OK) {
            err = nvs_commit(nvs);
        }
        nvs_close(nvs);
    }
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Could not clear rejected API key: %s", esp_err_to_name(err));
        return;
    }
    ESP_LOGW(TAG, "OpenAI rejected the API key. Restarting in setup mode");
    esp_restart();
}
