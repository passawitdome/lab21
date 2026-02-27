#include <windows.h>
#include <stdio.h>
#include <string.h>

HWND hEdit1, hEdit2;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {

    switch(msg) {

        case WM_CREATE:
            CreateWindow("STATIC", "Please input two numbers",
                WS_VISIBLE | WS_CHILD,
                40, 20, 170, 20,
                hwnd, NULL, NULL, NULL);

            hEdit1 = CreateWindow("EDIT", "",
                WS_VISIBLE | WS_CHILD | WS_BORDER,
                60, 50, 120, 25,
                hwnd, NULL, NULL, NULL);

            hEdit2 = CreateWindow("EDIT", "",
                WS_VISIBLE | WS_CHILD | WS_BORDER,
                60, 80, 120, 25,
                hwnd, NULL, NULL, NULL);

            CreateWindow("BUTTON", "+",
                WS_VISIBLE | WS_CHILD,
                40, 120, 40, 30,
                hwnd, (HMENU)1, NULL, NULL);

            CreateWindow("BUTTON", "-",
                WS_VISIBLE | WS_CHILD,
                85, 120, 40, 30,
                hwnd, (HMENU)2, NULL, NULL);

            CreateWindow("BUTTON", "*",
                WS_VISIBLE | WS_CHILD,
                130, 120, 40, 30,
                hwnd, (HMENU)3, NULL, NULL);

            CreateWindow("BUTTON", "/",
                WS_VISIBLE | WS_CHILD,
                175, 120, 40, 30,
                hwnd, (HMENU)4, NULL, NULL);
            break;

        case WM_COMMAND:
        {
            if (HIWORD(wParam) != BN_CLICKED)
                break;

            int buttonID = LOWORD(wParam);
            if (buttonID < 1 || buttonID > 4)
                break;

            char num1[100], num2[100], result[100];
            double x, y, ans = 0;

            GetWindowText(hEdit1, num1, 100);
            GetWindowText(hEdit2, num2, 100);

            if (num1[0] == '\0' || num2[0] == '\0') {
                MessageBox(hwnd, "Please input both numbers", "Error", MB_OK);
                return 0;
            }

            x = atof(num1);
            y = atof(num2);

            switch(buttonID) {
                case 1: ans = x + y; break;
                case 2: ans = x - y; break;
                case 3: ans = x * y; break;
                case 4:
                    if (y == 0) {
                        MessageBox(hwnd, "Cannot divide by zero", "Error", MB_OK);
                        return 0;
                    }
                    ans = x / y;
                    break;
            }

            sprintf(result, "%.2f", ans);
            MessageBox(hwnd, result, "Result", MB_OK);
        }
        break;

        case WM_DESTROY:
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE,
                   LPSTR, int) {

    WNDCLASSEX wc = {0};
    HWND hwnd;
    MSG msg;

    wc.cbSize = sizeof(WNDCLASSEX);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(200, 0, 100));
    wc.lpszClassName = "CalculatorClass";

    RegisterClassEx(&wc);

    hwnd = CreateWindowEx(
        0,
        "CalculatorClass",
        "My Calculator",
        WS_VISIBLE | WS_OVERLAPPED | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        250,
        200,
        NULL, NULL, hInstance, NULL);

    while(GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return msg.wParam;
}