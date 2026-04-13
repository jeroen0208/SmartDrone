#pragma once

#include <windows.h>

#include "smart_drone/SystemState.hpp"
#include "smart_drone/UserInput.hpp"

class GraphicalUI
{
public:
    bool Initialize();
    void ProcessMessages(int maxMicroseconds);
    bool IsRunning() const;
    bool IsSimulationPaused() const;

    void Render(const SystemState &state);
    bool ConsumeLatestUserInput(UserInput &input);

private:
    static LRESULT CALLBACK WindowProc(HWND windowHandle, UINT message, WPARAM wParam, LPARAM lParam);
    void HandleApplyAltitudeButton();
    void HandleApplyModeButton();
    void HandlePauseButton();
    void HandleStartButton();

    HWND mainWindow{nullptr};
    HWND altitudeLabel{nullptr};
    HWND targetInput{nullptr};
    HWND modeAltitudeHoldRadio{nullptr};
    HWND modeManualRadio{nullptr};
    HWND applyAltitudeButton{nullptr};
    HWND applyModeButton{nullptr};
    HWND pauseButton{nullptr};
    HWND startButton{nullptr};
    HWND runStateLabel{nullptr};
    HWND modeStateLabel{nullptr};
    HWND validationLabel{nullptr};

    bool running{false};
    bool simulationPaused{false};
    bool hasPendingInput{false};
    int uiRefreshCounter{0};
    UserInput pendingInput{};
    SystemState latestState{};
};
