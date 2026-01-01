#ifndef UNICODE
#define UNICODE
#endif

#include <windows.h>

#define global_variable static

global_variable bool GlobalRunning;

LRESULT CALLBACK Win32MainWindowCallback(HWND instance, UINT message, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = 0;

    switch (message)
    {
    case WM_DESTROY:
    {
        GlobalRunning = false;
    }
    break;
    case WM_CLOSE:
    {
        GlobalRunning = false;
    }
    break;
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(instance, &ps);

        // All painting occurs here, between BeginPaint and EndPaint.

        FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));

        EndPaint(instance, &ps);
    }
    break;
    default:
    {
        result = DefWindowProc(instance, message, wParam, lParam);
    }
    break;
    }

    return result;
}


int WINAPI wWinMain(HINSTANCE instance, HINSTANCE prevInstance, PWSTR commandLine, int showCode)
{
    // Register the window class.
    const wchar_t CLASS_NAME[] = L"Clock";

    WNDCLASS wc = { };

    wc.lpfnWndProc = Win32MainWindowCallback;
    wc.hInstance = instance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    // Create the window.

    int windowWidth = 250;
    int windowHeight = 250;

    HWND window = CreateWindowEx(
        0,                    // Optional window styles.
        CLASS_NAME,           // Window class
        L"Clock",             // Window text
        WS_OVERLAPPEDWINDOW,  // Window style

        // Size and position
        CW_USEDEFAULT, CW_USEDEFAULT, windowWidth, windowHeight,

        NULL,       // Parent window
        NULL,       // Menu
        instance,  // Instance handle
        NULL        // Additional application data
    );

    if (window)
    {
        GlobalRunning = true;
        ShowWindow(window, showCode);



        while(GlobalRunning)
        {
            // Run the message loop.
            MSG Message;
            while (PeekMessage(&Message, 0, 0, 0, PM_REMOVE))
            {
                if (Message.message == WM_QUIT)
                {
                    GlobalRunning = false;
                }

                TranslateMessage(&Message);
                DispatchMessage(&Message);
            }
        }
    }

    return 0;
}