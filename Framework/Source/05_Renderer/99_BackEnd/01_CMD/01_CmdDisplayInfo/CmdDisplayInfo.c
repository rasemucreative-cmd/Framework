#include <windows.h>
#include <stdio.h>
#include "CmdDisplayInfo.h"

#include <windows.h>
#include <limits.h>

#include "CmdDisplayInfo.h"

int CmdDisplayInfo_Get(CmdDisplayInfo* _ptrInfo)
{
    if (_ptrInfo == NULL)
    {
        return 1;
    }

    /* 標準出力ハンドルを取得 */
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);

    if (handle == INVALID_HANDLE_VALUE || handle == NULL)
    {
        return 2;
    }

    /* コンソール画面情報を取得 */
    CONSOLE_SCREEN_BUFFER_INFO screenInfo = {0};
    int screenDebugResult = 0;

    if (!(screenDebugResult = GetConsoleScreenBufferInfo(
        handle,
        &screenInfo
    )))
    {
        return 3;
    }

    /* フォント情報を取得 */
    CONSOLE_FONT_INFOEX fontInfo = {0};

    fontInfo.cbSize = sizeof(fontInfo);
    int fontDebugResult = 0;

    if (!(fontDebugResult = GetCurrentConsoleFontEx(
        handle,
        FALSE,
        &fontInfo
    )))
    {
        return 4;
    }

    /* 表示領域の寸法 */
    int windowWidth =
        screenInfo.srWindow.Right -
        screenInfo.srWindow.Left + 1;

    int windowHeight =
        screenInfo.srWindow.Bottom -
        screenInfo.srWindow.Top + 1;

    /* スクリーンバッファの寸法 */
    int bufferWidth = screenInfo.dwSize.X;
    int bufferHeight = screenInfo.dwSize.Y;

    /* フォントの寸法 */
    int cellWidth = fontInfo.dwFontSize.X;
    int cellHeight = fontInfo.dwFontSize.Y;

    printf("ScreenInfo result: %d\n", screenDebugResult);
    printf("FontInfo result: %d\n",fontDebugResult);

    printf("windowHeight: %d\n", windowHeight);
    printf("windowWidth: %d\n", windowWidth);

    printf("Font X     : %d\n", (int)fontInfo.dwFontSize.X);
    printf("Font Y     : %d\n", (int)fontInfo.dwFontSize.Y);

    cellWidth = (int)fontInfo.dwFontSize.X;
    cellHeight = (int)fontInfo.dwFontSize.Y;

    printf("cellWidth  : %d\n", cellWidth);
    printf("cellHeight : %d\n", cellHeight);

    if (cellWidth <= 0 || cellHeight <= 0)
    {
        cellWidth = 0;
        cellHeight = 0;
    }

    unsigned int pixelWidth = 0u;
    unsigned int pixelHeight = 0u;

    if(cellWidth > 0 && cellHeight > 0){
        pixelHeight = (unsigned int)windowHeight *
                      (unsigned int)cellHeight;

        pixelWidth = (unsigned int)windowWidth *
                     (unsigned int)cellWidth;
    }

    /* 寸法の検証 */
    if (windowWidth <= 0 || windowHeight <= 0)
    {
        return 5;
    }

    if (bufferWidth <= 0 || bufferHeight <= 0)
    {
        return 5;
    }

    _ptrInfo->windowWidth = (unsigned int)windowWidth;
    _ptrInfo->windowHeight = (unsigned int)windowHeight;

    _ptrInfo->bufferWidth = (unsigned int)bufferWidth;
    _ptrInfo->bufferHeight = (unsigned int)bufferHeight;

    _ptrInfo->cellWidth = (unsigned int)cellWidth;
    _ptrInfo->cellHeight = (unsigned int)cellHeight;

    _ptrInfo->pixelWidth = pixelWidth;
    _ptrInfo->pixelHeight = pixelHeight;

    return 0;
}