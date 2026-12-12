#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include <stddef.h>

typedef struct Color Color;
typedef struct PixelBuffer PixelBuffer;

typedef struct FrameBuffer FrameBuffer;

FrameBuffer* FrameBuffer_Create(
    long long int _width,
    long long int _height
);

void FrameBuffer_Destroy(FrameBuffer** _wptrBuffer);

PixelBuffer* FrameBuffer_GetPixels(const FrameBuffer* _ptrBuffer);

const Color* FrameBuffer_GetPixelColors(const FrameBuffer *_ptrBuffer);

size_t FrameBuffer_GetWidth(const FrameBuffer* _ptrBuffer);

size_t FrameBuffer_GetHeight(const FrameBuffer* _ptrBuffer);

#endif /** FRAMEBUFFER_H */