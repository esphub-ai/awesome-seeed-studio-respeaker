#pragma once

constexpr unsigned realtime_api_key_capacity = 512;

void realtime_prepare();
const char *realtime_api_key();
void realtime_reject_api_key();
