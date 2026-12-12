#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
// #include <string.h>
#include <stdlib.h>
#include <Renderer.h>
#include <Color.h>
#include <PixelBuffer.h>
#include <FrameBuffer.h>

typedef struct Renderer{
    FrameBuffer* _ptrBackBuffer;
    FrameBuffer* _ptrFrontBuffer;
    int isDrawing;
} Renderer;

Renderer* createRenderer(size_t _width, size_t _height)
{
    Renderer* renderer = malloc(sizeof(Renderer));

    if(renderer == NULL){
        return NULL;
    }

    renderer->_ptrBackBuffer = NULL;
    renderer->_ptrFrontBuffer = NULL;
    renderer->isDrawing = 0;

    renderer->_ptrBackBuffer = FrameBuffer_Create(
        _width,
        _height
    );

    if(renderer->_ptrBackBuffer == NULL){
        free(renderer);
        return NULL;
    }

    renderer->_ptrFrontBuffer = FrameBuffer_Create(
        _width,
        _height
    );

    if(renderer->_ptrFrontBuffer == NULL){
        free(renderer);
        return NULL;
    }

    return renderer;
}

void* destroyRenderer(Renderer** _wptrRenderer){
    if(_wptrRenderer == NULL || *_wptrRenderer == NULL) return NULL;

    //Renderer* renderer = *_wptrRenderer;
    FrameBuffer* front = (*_wptrRenderer)->_ptrFrontBuffer;
    FrameBuffer* back = (*_wptrRenderer)->_ptrBackBuffer;

    if(front != NULL){
        FrameBuffer_Destroy(&front);
        if(front != NULL){
            return NULL;
        }else{
            (*_wptrRenderer)->_ptrFrontBuffer = NULL;
        }
    }

    if(back != NULL){
        FrameBuffer_Destroy(&back);
        if(back != NULL){
            return NULL;
        }else{
            (*_wptrRenderer)->_ptrBackBuffer = NULL;
        }
    }

    if(*_wptrRenderer == NULL) return NULL;
    free((*_wptrRenderer));
    *_wptrRenderer = NULL;

    // if(_wptrRenderer == NULL) return NULL;
    // free(_wptrRenderer);
    //_wptrRenderer = NULL;

    return NULL;
}

int swapBuffers(Renderer* _ptrRenderer)
{
    if(_ptrRenderer == NULL) return -1;
    FrameBuffer* temp = _ptrRenderer->_ptrBackBuffer;
    _ptrRenderer->_ptrBackBuffer = _ptrRenderer->_ptrFrontBuffer;
    _ptrRenderer->_ptrFrontBuffer = temp;
    return 0;
}

int draw(Renderer *_ptrRenderer, const size_t _bufferWidth, const size_t _bufferHeight)
{
    if(_ptrRenderer == NULL) return -1;
    FrameBuffer* front = _ptrRenderer->_ptrFrontBuffer;
    FrameBuffer* back = _ptrRenderer->_ptrBackBuffer;

    if(front == NULL || back == NULL) return -2;

    PixelBuffer* frontPixelBuffer = FrameBuffer_GetPixels(front);
    PixelBuffer* backPixelBuffer = FrameBuffer_GetPixels(back);

    if(frontPixelBuffer == NULL || backPixelBuffer == NULL){
        return -3;
    }

    if(_bufferWidth == 0 || _bufferHeight == 0) return -1;

    if(PixelBuffer_GetWidth(frontPixelBuffer) != _bufferWidth ||
       PixelBuffer_GetWidth(backPixelBuffer) != _bufferWidth ||
       PixelBuffer_GetHeight(frontPixelBuffer) != _bufferHeight ||
       PixelBuffer_GetHeight(backPixelBuffer) != _bufferHeight
    ){
        return -4;
    }

    if(_bufferWidth > (SIZE_MAX) / 64){
        return -1;
    }

    size_t capacity = _bufferWidth * 64 + 1;

    char* rowBuffer = malloc(capacity);

    if(rowBuffer == NULL) return -1;

    for(size_t y = 0; y < _bufferHeight; ++y){
        size_t used = 0;
        for(size_t x = 0; x < _bufferWidth; ++x){
            Color foreGround = {0};
            Color* ptrFore = &foreGround;
            PixelBuffer_GetPixel(
                frontPixelBuffer,
                 x, y,
                 &ptrFore
            );

            Color backGround = {0};
            Color* ptrBack = &backGround;
            PixelBuffer_GetPixel(
                frontPixelBuffer,
                 x, y,
                 &ptrBack
            );

            int writen = snprintf(
                rowBuffer + used,
                capacity - used,
                "\x1b[38;2;%u;%u;%um"
                "\x1b[48;2;%u;%u;%um"
                "❚"
                "\x1b[0m",
                ptrFore->Red,
                ptrFore->Green,
                ptrFore->Blue,

                ptrBack->Red,
                ptrBack->Green,
                ptrBack->Blue
            );

            if(writen < 0 || (size_t)writen >= capacity - used){
                free(rowBuffer);
                return -1;
            }

            used += (size_t)writen;
        }

        if(fwrite(rowBuffer, 1, used, stderr) != used){
            free(rowBuffer);
            return -1;
        }

        if(fwrite("\n",1,1,stderr) != 1){
            free(rowBuffer);
            return -1;
        }
        // swapBuffers(_ptrRenderer);
    }
    fflush(stderr);
    free(rowBuffer);
    return 0;
}