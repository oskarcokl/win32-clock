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
global_variable ID2D1SolidColorBrush *GlobalLineBrush;
global_variable ID2D1SolidColorBrush *GlobalSecondsBrush;


void Render(HWND window)
{
    PAINTSTRUCT ps;
    BeginPaint(window, &ps);

    GlobalRenderTarget->BeginDraw();

    GlobalRenderTarget->Clear(D2D1::ColorF(D2D1::ColorF::Blue));
    D2D1_ELLIPSE ellipse;

    D2D1_SIZE_F size = GlobalRenderTarget->GetSize();
    float x = size.width / 2;
    float y = size.height / 2;
    float radius = min(x, y);
    D2D1_POINT_2F centerPoint = D2D1::Point2F(x, y);
    ellipse = D2D1::Ellipse(centerPoint, radius, radius);

    GlobalRenderTarget->FillEllipse(ellipse, GlobalBrush);

    SYSTEMTIME time;
    GetLocalTime(&time);



    {
        // Draw minute hand
        D2D_POINT_2F startPoint = {};
        startPoint.x = centerPoint.x;
        startPoint.y = centerPoint.y;

        D2D_POINT_2F endPoint = {};
        endPoint.x = centerPoint.x;
        endPoint.y = centerPoint.y - (centerPoint.y * 0.9f);

        FLOAT strokeWidth = 2.0f;

        float minRotation = time.wMinute * 6;

        GlobalRenderTarget->SetTransform(D2D1::Matrix3x2F::Rotation(minRotation, centerPoint));
        GlobalRenderTarget->DrawLine(startPoint, endPoint, GlobalLineBrush, strokeWidth);
    }

    {
        // Draw hour hand
        D2D_POINT_2F startPoint = {};
        startPoint.x = centerPoint.x;
        startPoint.y = centerPoint.y;

        D2D_POINT_2F endPoint = {};
        endPoint.x = centerPoint.x;
        endPoint.y = centerPoint.y - (centerPoint.y * 0.7f);

        FLOAT strokeWidth = 5.0f;

        float hourRotation = time.wHour * 30;

        GlobalRenderTarget->SetTransform(D2D1::Matrix3x2F::Rotation(hourRotation, centerPoint));
        GlobalRenderTarget->DrawLine(startPoint, endPoint, GlobalLineBrush, strokeWidth);
    }

    {
        // Draw seconds hand
        D2D_POINT_2F startPoint = {};
        startPoint.x = centerPoint.x;
        startPoint.y = centerPoint.y;

        D2D_POINT_2F endPoint = {};
        endPoint.x = centerPoint.x;
        endPoint.y = centerPoint.y - (centerPoint.y * 0.8f);

        FLOAT strokeWidth = 1.0f;

        float secondRotation = time.wSecond * 6;

        GlobalRenderTarget->SetTransform(D2D1::Matrix3x2F::Rotation(secondRotation, centerPoint));
        GlobalRenderTarget->DrawLine(startPoint, endPoint, GlobalSecondsBrush, strokeWidth);
    }

    {
        // Draw hour marks
        D2D_POINT_2F startPoint = {};
        startPoint.x = centerPoint.x;
        startPoint.y = 0;

        D2D_POINT_2F endPoint = {};
        endPoint.x = centerPoint.x;
        endPoint.y = centerPoint.y * 0.1;

        FLOAT strokeWidth = 10.0f;

        float rotation = 0.0f;

        for (int i = 0; i < 12; i++)
        {
            rotation = 30 * i;
            GlobalRenderTarget->SetTransform(D2D1::Matrix3x2F::Rotation(rotation, centerPoint));
            GlobalRenderTarget->DrawLine(startPoint, endPoint, GlobalLineBrush, strokeWidth);
        }

    }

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
            RECT rect;
            GetClientRect(window, &rect);
            D2D1_SIZE_U size = D2D1::SizeU(rect.right, rect.bottom);

            GlobalRenderTarget->Resize(size);
            Render(window);
        }
    }
    break;
    case WM_SIZING:
    {
        if (GlobalRenderTarget)
        {
            RECT *rect = (RECT *)lParam;

            // Get non-client area overhead. Basically we create a window that
            // doesn't have a client, so the width and height is equal to the
            // border and toolbar of the window.
            RECT nonRect = {0, 0, 0, 0};
            DWORD style = GetWindowLong(window, GWL_STYLE);
            DWORD exStyle = GetWindowLong(window, GWL_EXSTYLE);
            AdjustWindowRectEx(&nonRect, style, FALSE, exStyle);

            int noClientWidth = nonRect.right - nonRect.left;  // border width total
            int noClientHeight = nonRect.bottom - nonRect.top; // title bar + borders

            // Current window size -> client size
            int windowWidth = rect->right - rect->left;
            int windowHeight = rect->bottom - rect->top;
            int clientWidth = windowWidth - noClientWidth;
            int clientHeight = windowHeight - noClientHeight;

            // Adjust based on drag edge
            switch (wParam)
            {
            case WMSZ_LEFT:
            case WMSZ_RIGHT:
            {
                clientHeight = clientWidth;
                rect->bottom = rect->top + clientHeight + noClientHeight;
            }
            break;
            case WMSZ_TOP:
            case WMSZ_BOTTOM:
            {

                // Height changed, adjust width
                clientWidth = clientHeight;
                rect->right = rect->left + clientWidth + noClientWidth;
            }
            break;
            case WMSZ_TOPLEFT:
            case WMSZ_TOPRIGHT:
            {
                clientHeight = clientWidth;
                rect->top = rect->bottom - clientHeight - noClientHeight;
            }
            break;
            case WMSZ_BOTTOMLEFT:
            case WMSZ_BOTTOMRIGHT:
            {
                clientHeight = clientWidth;
                rect->bottom = rect->top + clientHeight + noClientHeight;
            }
            break;
            }

            result = TRUE;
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

    RECT initialClientRect = {CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT + 250, CW_USEDEFAULT + 250};
    DWORD style = WS_OVERLAPPEDWINDOW;
    DWORD exStyle = 0;
    AdjustWindowRectEx(&initialClientRect, style, FALSE, exStyle);

    int windowWidth = initialClientRect.right - initialClientRect.left;
    int windowHeight = initialClientRect.bottom - initialClientRect.top;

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
                if(SUCCEEDED(GlobalRenderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Green, 1.0f), &GlobalBrush)) &&
                   SUCCEEDED(GlobalRenderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Orange, 1.0f), &GlobalLineBrush)) &&
                   SUCCEEDED(GlobalRenderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::White, 1.0f), &GlobalSecondsBrush)))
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