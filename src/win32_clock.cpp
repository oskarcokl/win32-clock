#ifndef UNICODE
#define UNICODE
#endif

#include <windows.h>
#include <d2d1.h>

#define global_variable static

global_variable bool GlobalRunning;
global_variable ID2D1HwndRenderTarget *GlobalRenderTarget;
global_variable ID2D1Factory *GlobalD2dFactory;
global_variable ID2D1SolidColorBrush *GlobalBrush;


void Render(HWND window)
{
    PAINTSTRUCT ps;
    BeginPaint(window, &ps);

    GlobalRenderTarget->BeginDraw();

    GlobalRenderTarget->Clear(D2D1::ColorF(D2D1::ColorF::SkyBlue));
    D2D1_ELLIPSE ellipse;

    D2D1_SIZE_F size = GlobalRenderTarget->GetSize();
    float x = size.width / 2;
    float y = size.height / 2;
    float radius = min(x, y);
    ellipse = D2D1::Ellipse(D2D1::Point2F(x, y), radius, radius);

    GlobalRenderTarget->FillEllipse(ellipse, GlobalBrush);

    GlobalRenderTarget->EndDraw();
    EndPaint(window, &ps);
}


LRESULT CALLBACK Win32MainWindowCallback(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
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
    case WM_SIZE:
    {
        if (GlobalRenderTarget)
        {
            RECT rc;
            GetClientRect(window, &rc);

            D2D1_SIZE_U size = D2D1::SizeU(rc.right, rc.bottom);

            GlobalRenderTarget->Resize(size);
            Render(window);
        }
    }
    break;
    default:
    {
        result = DefWindowProc(window, message, wParam, lParam);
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

        if (SUCCEEDED(D2D1CreateFactory(
                D2D1_FACTORY_TYPE_SINGLE_THREADED, &GlobalD2dFactory)))
        {
            RECT rc;
            GetClientRect(window, &rc);

            D2D1_SIZE_U size = D2D1::SizeU(rc.right, rc.bottom);

            if (SUCCEEDED(GlobalD2dFactory->CreateHwndRenderTarget(
                    D2D1::RenderTargetProperties(),
                    D2D1::HwndRenderTargetProperties(window, size),
                    &GlobalRenderTarget)))
            {
                const D2D1_COLOR_F color = D2D1::ColorF(1.0f, 1.0f, 0);
                if(SUCCEEDED(GlobalRenderTarget->CreateSolidColorBrush(color, &GlobalBrush)))
                {
                    while (GlobalRunning)
                    {
                        // Process windows messages.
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

                        Render(window);
                    }
                }

            }
        }
    }

    return 0;
}