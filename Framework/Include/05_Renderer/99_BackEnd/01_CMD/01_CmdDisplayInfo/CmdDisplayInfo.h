#ifndef CMD_DISPLAY_INFO_H
#define CMD_DISPLAY_INFO_H

typedef struct CmdDisplayInfo
{
    /* 表示可能な文字数 */
    unsigned int windowWidth;
    unsigned int windowHeight;

    /* スクリーンバッファの文字数 */
    unsigned int bufferWidth;
    unsigned int bufferHeight;

    /* 文字セルのサイズ */
    unsigned int cellWidth;
    unsigned int cellHeight;

    /* 表示領域のピクセル相当サイズ */
    unsigned int pixelWidth;
    unsigned int pixelHeight;

} CmdDisplayInfo;

int CmdDisplayInfo_Get(CmdDisplayInfo* _ptrInfo);

#endif