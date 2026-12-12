#include <stdlib.h>
#include <memory.h>
#include <FrameBuffer.h>
#include <PixelBuffer.h>
#include <Color.h>

struct FrameBuffer{
    PixelBuffer* _ptrPixelBuffer;
    size_t _width;
    size_t _height;
};

// FrameBuffer* FrameBuffer_Create(
//     size_t _width,
//     size_t _height
// ){
//     if(_width == 0 || _height == 0){
//         return NULL;
//     }

//     FrameBuffer* frameBuffer = malloc(sizeof(FrameBuffer));
//     if(frameBuffer == NULL){
//         return NULL;
//     }

//     frameBuffer->_ptrPixelBuffer = CreateEmptyPixelBuffer(_width, _height);
//     if(frameBuffer->_ptrPixelBuffer == NULL){
//         free(frameBuffer);
//         return NULL;
//     }

//     frameBuffer->_width = _width;
//     frameBuffer->_height = _height;

//     return frameBuffer;
// }

int Set_FramePixelBuffer(
    Color** _wptrPixelBuffer,
    size_t _width,
    size_t _height,
    const Color *const _ptrPixelBase,
    size_t _pixelBaseCount
){
    if(*_wptrPixelBuffer == NULL) return -1;
    if(_width <= 0 || _height <= 0) return -1;

    (*_wptrPixelBuffer) = malloc(sizeof(Color) * _width * _height);
    if(*_wptrPixelBuffer == NULL) return -1;

    if(_ptrPixelBase == NULL ||
        (_pixelBaseCount == 0 &&
            _pixelBaseCount > _width * _height))
            return -1;

    for(size_t i = 0; i < _width * _height; ++i){
        (*_wptrPixelBuffer)[i].Red   = _ptrPixelBase[i % _pixelBaseCount].Red;
        (*_wptrPixelBuffer)[i].Green = _ptrPixelBase[i % _pixelBaseCount].Green;
        (*_wptrPixelBuffer)[i].Blue  = _ptrPixelBase[i % _pixelBaseCount].Blue;
        (*_wptrPixelBuffer)[i].Alpha = _ptrPixelBase[i % _pixelBaseCount].Alpha;
    }

    for (size_t y = 0; y < _height; ++y)
    {
        for (size_t x = 0; x < _width; ++x)
        {
            size_t pixelIndex = y * _width + x;
            Color baseColor = (*_wptrPixelBuffer)[pixelIndex];

            unsigned char alpha = (*_wptrPixelBuffer)[pixelIndex].Alpha;
            unsigned char invAlpha = 255 - alpha;

            Color blendedColor;
            blendedColor.Red   = ((*_wptrPixelBuffer)[pixelIndex].Red   * alpha + baseColor.Red   * invAlpha) / 255;
            blendedColor.Green = ((*_wptrPixelBuffer)[pixelIndex].Green * alpha + baseColor.Green * invAlpha) / 255;
            blendedColor.Blue  = ((*_wptrPixelBuffer)[pixelIndex].Blue  * alpha + baseColor.Blue  * invAlpha) / 255;
            blendedColor.Alpha = 255;

            (*_wptrPixelBuffer)[pixelIndex] = blendedColor;
        }
    }


    return 0;
}

/*
 * FrameBufferを生成する
 *
 * 戻り値:
 * 0 : 成功
 * 1 : 引数が不正
 * 2 : サイズが大きすぎる
 * 3 : メモリ確保失敗
 */
FrameBuffer* FrameBuffer_Create(
    long long int _width,
    long long int _height
){
    if(_width == 0 || _height == 0){
        return NULL;
    }

    FrameBuffer* frameBuffer = malloc(sizeof(FrameBuffer));
    if(frameBuffer == NULL){
        return NULL;
    }

    frameBuffer->_ptrPixelBuffer = CreateEmptyPixelBuffer(_width, _height);
    if(frameBuffer->_ptrPixelBuffer == NULL){
        free(frameBuffer);
        return NULL;
    }

    frameBuffer->_width = _width;
    frameBuffer->_height = _height;

    return frameBuffer;
}

PixelBuffer* FrameBuffer_GetPixels(const FrameBuffer* _ptrBuffer){
    return _ptrBuffer->_ptrPixelBuffer;
}


const Color* FrameBuffer_GetPixelColors(const FrameBuffer *_ptrBuffer)
{
    return PixelBuffer_GetPixels(_ptrBuffer->_ptrPixelBuffer);
}

size_t FrameBuffer_GetWidth(const FrameBuffer *_ptrBuffer)
{
    return _ptrBuffer->_width;
}


size_t FrameBuffer_GetHeight(const FrameBuffer *_ptrBuffer)
{
    return _ptrBuffer->_height;
}

void FrameBuffer_Destroy(FrameBuffer** _ptrFrameBuffer)
{
    if((*_ptrFrameBuffer) == NULL){
        return;
    }

    DestroyPixelBuffer(&((*_ptrFrameBuffer)->_ptrPixelBuffer));
    (*_ptrFrameBuffer)->_ptrPixelBuffer = NULL;

    free((*_ptrFrameBuffer));
    (*_ptrFrameBuffer) = NULL;

    return;
}