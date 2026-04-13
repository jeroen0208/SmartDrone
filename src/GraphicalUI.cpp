#include "smart_drone/GraphicalUI.hpp"

#include <windows.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <chrono>

namespace
{
    constexpr char kWindowClassName[] = "SmartDroneUIWindow";
    constexpr int kTargetInputId = 1001;
    constexpr int kApplyAltitudeButtonId = 1002;
    constexpr int kApplyModeButtonId = 1007;
    constexpr int kModeAltitudeHoldRadioId = 1005;
    constexpr int kModeManualRadioId = 1006;
    constexpr int kPauseButtonId = 1003;
    constexpr int kStartButtonId = 1004;
} // namespace

bool GraphicalUI::Initialize()
{
    HINSTANCE instance = GetModuleHandleA(nullptr);

    WNDCLASSA windowClass{};
    windowClass.lpfnWndProc = &GraphicalUI::WindowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = kWindowClassName;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);

    if (!RegisterClassA(&windowClass))
    {
        return false;
    }

    HWND window = CreateWindowExA(
        0,
        kWindowClassName,
        "Smart Drone UI",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        430,
        320,
        nullptr,
        nullptr,
        instance,
        this);

    if (!window)
    {
        return false;
    }

    mainWindow = window;

    HWND altitudeText = CreateWindowExA(
        0,
        "STATIC",
        "Current altitude: 0.00 m   Target altitude: 0.00 m",
        WS_VISIBLE | WS_CHILD,
        20,
        20,
        370,
        24,
        window,
        nullptr,
        instance,
        nullptr);

    HWND targetText = CreateWindowExA(
        0,
        "STATIC",
        "Target altitude (m):",
        WS_VISIBLE | WS_CHILD,
        20,
        60,
        160,
        24,
        window,
        nullptr,
        instance,
        nullptr);

    (void)targetText;

    HWND input = CreateWindowExA(
        WS_EX_CLIENTEDGE,
        "EDIT",
        "10.0",
        WS_VISIBLE | WS_CHILD | ES_AUTOHSCROLL,
        190,
        58,
        100,
        24,
        window,
        reinterpret_cast<HMENU>(kTargetInputId),
        instance,
        nullptr);

    HWND applyAltitude = CreateWindowExA(
        0,
        "BUTTON",
        "Apply altitude",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        275,
        57,
        130,
        26,
        window,
        reinterpret_cast<HMENU>(kApplyAltitudeButtonId),
        instance,
        nullptr);

    HWND modeLabel = CreateWindowExA(
        0,
        "STATIC",
        "Flight mode:",
        WS_VISIBLE | WS_CHILD,
        20,
        95,
        120,
        24,
        window,
        nullptr,
        instance,
        nullptr);

    HWND modeAltitudeHold = CreateWindowExA(
        0,
        "BUTTON",
        "Altitude hold",
        WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON | WS_GROUP,
        120,
        95,
        120,
        24,
        window,
        reinterpret_cast<HMENU>(kModeAltitudeHoldRadioId),
        instance,
        nullptr);

    HWND modeManual = CreateWindowExA(
        0,
        "BUTTON",
        "Manual",
        WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON,
        235,
        95,
        80,
        24,
        window,
        reinterpret_cast<HMENU>(kModeManualRadioId),
        instance,
        nullptr);

    HWND applyMode = CreateWindowExA(
        0,
        "BUTTON",
        "Apply mode",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        315,
        94,
        90,
        26,
        window,
        reinterpret_cast<HMENU>(kApplyModeButtonId),
        instance,
        nullptr);

    SendMessageA(modeAltitudeHold, BM_SETCHECK, BST_CHECKED, 0);

    HWND pause = CreateWindowExA(
        0,
        "BUTTON",
        "Pause",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        190,
        130,
        95,
        28,
        window,
        reinterpret_cast<HMENU>(kPauseButtonId),
        instance,
        nullptr);

    HWND start = CreateWindowExA(
        0,
        "BUTTON",
        "Start",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        290,
        130,
        95,
        28,
        window,
        reinterpret_cast<HMENU>(kStartButtonId),
        instance,
        nullptr);

    HWND runStateText = CreateWindowExA(
        0,
        "STATIC",
        "Simulation: Running",
        WS_VISIBLE | WS_CHILD,
        20,
        140,
        180,
        26,
        window,
        nullptr,
        instance,
        nullptr);

    HWND modeStateText = CreateWindowExA(
        0,
        "STATIC",
        "Current mode: Altitude hold",
        WS_VISIBLE | WS_CHILD,
        20,
        170,
        220,
        26,
        window,
        nullptr,
        instance,
        nullptr);

    HWND validationText = CreateWindowExA(
        0,
        "STATIC",
        "",
        WS_VISIBLE | WS_CHILD,
        20,
        202,
        365,
        26,
        window,
        nullptr,
        instance,
        nullptr);

    altitudeLabel = altitudeText;
    targetInput = input;
    modeAltitudeHoldRadio = modeAltitudeHold;
    modeManualRadio = modeManual;
    applyAltitudeButton = applyAltitude;
    applyModeButton = applyMode;
    pauseButton = pause;
    startButton = start;
    runStateLabel = runStateText;
    modeStateLabel = modeStateText;
    validationLabel = validationText;

    (void)modeLabel;

    ShowWindow(window, SW_SHOW);
    UpdateWindow(window);

    running = true;
    return true;
}

void GraphicalUI::ProcessMessages(int maxMicroseconds)
{
    MSG message{};
    std::chrono::steady_clock::time_point startTime = std::chrono::steady_clock::now();
    std::chrono::microseconds maxDuration(maxMicroseconds);

    while ((std::chrono::steady_clock::now() - startTime) < maxDuration)
    {
        if (!PeekMessageA(&message, nullptr, 0, 0, PM_REMOVE))
        {
            break;
        }

        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
}

bool GraphicalUI::IsRunning() const
{
    return running;
}

bool GraphicalUI::IsSimulationPaused() const
{
    return simulationPaused;
}

void GraphicalUI::Render(const SystemState &state)
{
    latestState = state;

    // Process at 40 Hz, but only refresh visible labels every 4 ticks (~10 Hz).
    uiRefreshCounter++;
    if (uiRefreshCounter < 4)
    {
        return;
    }
    uiRefreshCounter = 0;

    if (altitudeLabel)
    {
        char altitudeBuffer[128]{};
        std::snprintf(altitudeBuffer, sizeof(altitudeBuffer), "Current altitude: %.2f m   Target altitude: %.2f m", latestState.currentAltitude, latestState.targetAltitude);
        SetWindowTextA(altitudeLabel, altitudeBuffer);
    }

    if (modeStateLabel)
    {
        const char *modeText = latestState.currentMode == SystemState::FlightMode::Manual ? "Current mode: Manual" : "Current mode: Altitude hold";
        SetWindowTextA(modeStateLabel, modeText);
    }
}

bool GraphicalUI::ConsumeLatestUserInput(UserInput &input)
{
    if (!hasPendingInput)
    {
        return false;
    }

    hasPendingInput = false;
    input = pendingInput;
    return true;
}

LRESULT CALLBACK GraphicalUI::WindowProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    GraphicalUI *ui = nullptr;

    if (message == WM_NCCREATE)
    {
        CREATESTRUCTA *create = reinterpret_cast<CREATESTRUCTA *>(lParam);
        ui = static_cast<GraphicalUI *>(create->lpCreateParams);
        SetWindowLongPtrA(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(ui));
    }
    else
    {
        ui = reinterpret_cast<GraphicalUI *>(GetWindowLongPtrA(window, GWLP_USERDATA));
    }

    if (!ui)
    {
        return DefWindowProcA(window, message, wParam, lParam);
    }

    if (message == WM_COMMAND)
    {
        const int controlId = LOWORD(wParam);
        if (controlId == kApplyAltitudeButtonId)
        {
            ui->HandleApplyAltitudeButton();
            return 0;
        }
        if (controlId == kApplyModeButtonId)
        {
            ui->HandleApplyModeButton();
            return 0;
        }
        if (controlId == kPauseButtonId)
        {
            ui->HandlePauseButton();
            return 0;
        }
        if (controlId == kStartButtonId)
        {
            ui->HandleStartButton();
            return 0;
        }
        if (controlId == kTargetInputId && HIWORD(wParam) == EN_UPDATE)
        {
            // No-op, reserved for future real-time validation.
        }
    }
    else if (message == WM_CLOSE)
    {
        ui->running = false;
        DestroyWindow(window);
        return 0;
    }
    else if (message == WM_DESTROY)
    {
        ui->running = false;
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(window, message, wParam, lParam);
}

void GraphicalUI::HandleApplyAltitudeButton()
{
    if (!targetInput)
    {
        return;
    }

    char inputBuffer[64]{};
    GetWindowTextA(targetInput, inputBuffer, static_cast<int>(sizeof(inputBuffer)));

    char *parseEnd = nullptr;
    const float parsedValue = std::strtof(inputBuffer, &parseEnd);
    if (parseEnd == inputBuffer || *parseEnd != '\0' || parsedValue < 0.0f)
    {
        if (validationLabel)
        {
            SetWindowTextA(validationLabel, "Please enter a valid non-negative number.");
        }
        return;
    }

    if (parsedValue > 250.0f)
    {
        if (validationLabel)
        {
            SetWindowTextA(validationLabel, "Please enter a value less than or equal to 250.");
        }
        return;
    }

    pendingInput.targetAltitude = parsedValue;
    pendingInput.selectedMode = static_cast<UserInput::FlightMode>(latestState.currentMode);
    hasPendingInput = true;
    if (validationLabel)
    {
        SetWindowTextA(validationLabel, "Target altitude accepted.");
    }
}

void GraphicalUI::HandleApplyModeButton()
{
    pendingInput.targetAltitude = latestState.targetAltitude;
    if (modeManualRadio && SendMessageA(modeManualRadio, BM_GETCHECK, 0, 0) == BST_CHECKED)
    {
        pendingInput.selectedMode = UserInput::FlightMode::Manual;
    }
    else
    {
        pendingInput.selectedMode = UserInput::FlightMode::AltitudeHold;
    }
    hasPendingInput = true;
    if (validationLabel)
    {
        SetWindowTextA(validationLabel, "Flight mode accepted.");
    }
}

void GraphicalUI::HandlePauseButton()
{
    simulationPaused = true;
    if (runStateLabel)
    {
        SetWindowTextA(runStateLabel, "Simulation: Paused");
    }
}

void GraphicalUI::HandleStartButton()
{
    simulationPaused = false;
    if (runStateLabel)
    {
        SetWindowTextA(runStateLabel, "Simulation: Running");
    }
}
