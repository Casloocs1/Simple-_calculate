#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dwmapi.h>
#include "win_effect.h"

// Dự phòng nếu bản MinGW đang dùng thiếu hằng số Windows 11
#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif
#ifndef DWMWA_SYSTEMBACKDROP_TYPE
#define DWMWA_SYSTEMBACKDROP_TYPE 38
#endif

void EnableTransparentTitleBar(void* hwndPtr, bool darkMode, int backdropType) {
    HWND hwnd = static_cast<HWND>(hwndPtr);
    if (!hwnd) return;

    // 1. Ép title bar tông sáng (0) hoặc tối (1) theo màu app
    int useDark = darkMode ? 1 : 0;
    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &useDark, sizeof(useDark));

    // 2. Bo góc chuẩn Windows 11 (2 = DWMWCP_ROUND)
    int corner = 2;
    DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));

    // 3. Kéo nền kính mờ từ title bar xuống phủ kín toàn bộ cửa sổ
    MARGINS margins = { -1, -1, -1, -1 };
    DwmExtendFrameIntoClientArea(hwnd, &margins);

    // 4. Bật chất liệu kính mờ
    DwmSetWindowAttribute(hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdropType, sizeof(backdropType));
}
//AI code