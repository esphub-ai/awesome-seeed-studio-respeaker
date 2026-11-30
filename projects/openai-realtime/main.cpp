// SPDX-License-Identifier: MIT
#include "eh_agent.h"

extern "C" void respeaker_realtime_main();

extern "C" void app_main()
{
    ESP_ERROR_CHECK(eh_agent_start());
    ESP_ERROR_CHECK(eh_manage_wifi());
    respeaker_realtime_main();
}
