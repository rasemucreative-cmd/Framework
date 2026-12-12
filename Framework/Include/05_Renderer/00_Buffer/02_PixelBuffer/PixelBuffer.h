#ifndef PIXELBUFFER_H
#define PIXELBUFFER_H

#ifdef __cplusplus
extern "C"{
#endif

typedef struct Color Color;
typedef struct PixelBuffer PixelBuffer;

PixelBuffer* CreateEmptyPixelBuffer(size_t _width, size_t _height);
void DestroyPixelBuffer(PixelBuffer** _wptrPixelBuffer);

const Color *PixelBuffer_GetPixels(const PixelBuffer *_ptrPixelBuffer);
int PixelBuffer_SetPixels(
     PixelBuffer* _ptrPixelBuffer,
     const Color* _ptrSetColors,
     const size_t _colorLength
);

int PixelBuffer_Fill(PixelBuffer* _ptrPixelBuffer, const Color _fillColor);

size_t PixelBuffer_GetWidth(const PixelBuffer* _ptrPixelBuffer);
size_t PixelBuffer_GetHeight(const PixelBuffer* _ptrPixelBuffer);

int PixelBuffer_Clear(
     PixelBuffer* _ptrPixelBuffer,
     const Color* _clearColors,
     const size_t _clearCount
);

int PixelBuffer_GetPixel(
     PixelBuffer* _ptrPixelBuffer,
     size_t _targetX,
     size_t _targetY,
     Color** _wptrResult
);

#ifdef __cplusplus
}
#endif

#endif /** PIXELBUFFER_H */