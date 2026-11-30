#include <cassert>
#include <cstdio>

#include "device_state_machine.h"

int main()
{
    DeviceStateMachine device;
    const auto transition = [&](const char* input, DeviceState next) {
        std::printf("> %s\n", input);
        assert(device.TransitionTo(next));
        assert(device.GetState() == next);
    };
    transition("Boot", kDeviceStateStarting);
    transition("No saved Wi-Fi", kDeviceStateWifiConfiguring);
    transition("Network connected", kDeviceStateActivating);
    transition("Activation complete", kDeviceStateIdle);
    transition("Chat requested", kDeviceStateConnecting);
    transition("Voice session ready", kDeviceStateListening);
    transition("Response received", kDeviceStateSpeaking);
    transition("Playback finished", kDeviceStateIdle);
    transition("Provisioning requested", kDeviceStateWifiConfiguring);
    assert(!device.TransitionTo(kDeviceStateSpeaking));
    assert(device.GetState() == kDeviceStateWifiConfiguring);
}
