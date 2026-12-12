#include <stdlib.h>
#include <memory.h>
#include <PixelBuffer.h>
#include <Color.h>

struct PixelBuffer{
    Color* _ptrPixelData;
    size_t _width;
    size_t _height;
};

PixelBuffer* CreateEmptyPixelBuffer(size_t _width, size_t _height) {
    if (_width <= 0 || _height <= 0) {
        return NULL; // Invalid dimensions
    }

    if(_width > SIZE_MAX / _height) {
        return NULL; // Dimensions too large
    }

    size_t pixelCount = _width * _height;

    if(pixelCount > SIZE_MAX / sizeof(Color)) {
        return NULL; // Pixel count too large
    }

    PixelBuffer* pixelBuffer = malloc(sizeof(PixelBuffer));
    if (pixelBuffer == NULL) {
        return NULL; // Memory allocation failed
    }

    pixelBuffer->_ptrPixelData = malloc(sizeof(Color) * pixelCount);
    if (pixelBuffer->_ptrPixelData == NULL) {
        free(pixelBuffer);
        return NULL; // Memory allocation failed
    }

    pixelBuffer->_width = _width;
    pixelBuffer->_height = _height;

    return pixelBuffer; // Success
}

void DestroyPixelBuffer(PixelBuffer** _wptrPixelBuffer) {
    if (_wptrPixelBuffer == NULL || (*_wptrPixelBuffer) == NULL) {
        return; // Nothing to destroy
    }

    free((*_wptrPixelBuffer)->_ptrPixelData);
    (*_wptrPixelBuffer)->_ptrPixelData = NULL;

    free(*_wptrPixelBuffer);
    *_wptrPixelBuffer = NULL;
}

const Color *PixelBuffer_GetPixels(const PixelBuffer *_ptrPixelBuffer)
{
    if (_ptrPixelBuffer == NULL) {
        return NULL; // Invalid argument
    }
    return _ptrPixelBuffer->_ptrPixelData;
}

size_t PixelBuffer_GetWidth(const PixelBuffer *_ptrPixelBuffer)
{
    if (_ptrPixelBuffer == NULL) {
        return 0; // Invalid argument
    }
    return _ptrPixelBuffer->_width;
}

size_t PixelBuffer_GetHeight(const PixelBuffer* _ptrPixelBuffer) {
    if (_ptrPixelBuffer == NULL) {
        return 0; // Invalid argument
    }
    return _ptrPixelBuffer->_height;
}

int PixelBuffer_SetPixels(PixelBuffer *_ptrPixelBuffer, const Color *_ptrSetColors, const size_t _colorLength)
{
    if(_ptrPixelBuffer == NULL ||
        _ptrPixelBuffer->_ptrPixelData == NULL){
        return -1;
    }


    if(_colorLength == 0) return 0;

    if(_ptrSetColors == NULL) return -1;

    size_t pixelsLength = _ptrPixelBuffer->_width * _ptrPixelBuffer->_height;

    if(_colorLength > pixelsLength) return -2;

    memmove(_ptrPixelBuffer->_ptrPixelData, _ptrSetColors, sizeof(Color) * _colorLength);

    return 0;
}

int PixelBuffer_Clear(PixelBuffer* _ptrPixelBuffer, const Color* _clearColors, const size_t _clearCount)
{
     if (_ptrPixelBuffer == NULL ||
        _ptrPixelBuffer->_ptrPixelData == NULL ||
        _clearColors == NULL
    ) {
        return -1; // Invalid argument
    }

    size_t pixelCount = _ptrPixelBuffer->_width * _ptrPixelBuffer->_height;

    if(pixelCount != _clearCount) return -2;

    for (size_t i = 0; i < pixelCount; ++i) {
        _ptrPixelBuffer->_ptrPixelData[i] = _clearColors[i];
    }
    return 0;
}

int PixelBuffer_GetPixel(PixelBuffer* _ptrPixelBuffer,
     size_t _targetX, size_t _targetY,
     Color** _wptrResult
){
    if(_ptrPixelBuffer == NULL ||
        _ptrPixelBuffer->_ptrPixelData == NULL ||
    _wptrResult == NULL) return -1;

    if(_targetX >= _ptrPixelBuffer->_width ||
    _targetY >= _ptrPixelBuffer->_height) return -2;

    size_t index = _targetY * _ptrPixelBuffer->_width + _targetX;

    *_wptrResult = &_ptrPixelBuffer->_ptrPixelData[index];

    return 0;
}

int PixelBuffer_Fill(PixelBuffer* _ptrPixelBuffer, const Color _color){
    if(_ptrPixelBuffer == NULL) return -1;
    for(int y = 0; _ptrPixelBuffer->_height > y; ++y){
        for(int x = 0; _ptrPixelBuffer->_width > x; ++x){
            size_t index = y * _ptrPixelBuffer->_width + x;
            _ptrPixelBuffer->_ptrPixelData[index] = _color;
        }
    }
    return 0;
}