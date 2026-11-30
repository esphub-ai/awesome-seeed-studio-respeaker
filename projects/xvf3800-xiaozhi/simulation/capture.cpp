#include <cassert>
#include <cstdio>
#include <functional>

#include "device_state_machine.h"
#include "esp_log.h"

enum ListeningMode { kListeningModeAutoStop };
enum class PowerSaveLevel { PERFORMANCE };
constexpr int kAbortReasonNone = 0;
constexpr const char* TAG = "Application";

struct Board {
    static Board& GetInstance() { static Board board; return board; }
    void SetPowerSaveLevel(PowerSaveLevel) {}
};

struct Application {
    DeviceStateMachine state;
    ListeningMode listening_mode_ = kListeningModeAutoStop;

    struct Protocol {
        bool open = false;
        bool reject = false;

        bool IsAudioChannelOpened() const { return open; }
        bool OpenAudioChannel() {
            open = !reject;
            std::puts(open ? "Transport: simulated connection accepted" : "Transport: simulated connection rejected");
            return open;
        }
        void CloseAudioChannel() { open = false; }
    } transport, *protocol_ = &transport;

    struct {
        void EnableAudioTesting(bool) {}
    } audio_service_;

    static Application& GetInstance() { static Application app; return app; }
    DeviceState GetDeviceState() const { return state.GetState(); }
    void SetDeviceState(DeviceState next) { assert(state.TransitionTo(next)); }
    void Schedule(std::function<void()> task) { task(); }
    void StopNotification() { SetDeviceState(kDeviceStateIdle); }
    void AbortSpeaking(int) { SetDeviceState(kDeviceStateIdle); }
    ListeningMode GetDefaultListeningMode() const { return kListeningModeAutoStop; }
    void ToggleChatState() { HandleToggleChatEvent(); }
    void HandleToggleChatEvent();
    void ContinueOpenAudioChannel(ListeningMode);
    void SetListeningMode(ListeningMode);
};

#include "chat.inc"

struct SimBoard {
    struct {
        std::function<void()> click;
        std::function<void()> long_press;

        void OnClick(std::function<void()> callback) { click = callback; }
        void OnLongPress(std::function<void()> callback) { long_press = callback; }
    } boot_button_;

    void EnterWifiConfigMode() {
        Application::GetInstance().SetDeviceState(kDeviceStateWifiConfiguring);
    }

#include "button.inc"
};

int main()
{
    auto& app = Application::GetInstance();
    SimBoard board;
    board.InitializeButtons();

    std::puts("> Boot and short-press BOOT");
    app.SetDeviceState(kDeviceStateStarting);
    board.boot_button_.click();
    assert(app.GetDeviceState() == kDeviceStateWifiConfiguring);

    std::puts("> Simulated network and activation ready");
    app.SetDeviceState(kDeviceStateActivating);
    app.SetDeviceState(kDeviceStateIdle);

    std::puts("> Short-press BOOT with transport unavailable");
    app.transport.reject = true;
    board.boot_button_.click();
    assert(app.GetDeviceState() == kDeviceStateIdle);

    std::puts("> Short-press BOOT after transport recovery");
    app.transport.reject = false;
    board.boot_button_.click();
    assert(app.GetDeviceState() == kDeviceStateListening);

    std::puts("> Simulated speech response, then short-press BOOT");
    app.SetDeviceState(kDeviceStateSpeaking);
    board.boot_button_.click();
    assert(app.GetDeviceState() == kDeviceStateIdle);

    std::puts("> Long-press BOOT to reopen provisioning");
    board.boot_button_.long_press();
    assert(app.GetDeviceState() == kDeviceStateWifiConfiguring);
    assert(!app.state.TransitionTo(kDeviceStateSpeaking));
}
