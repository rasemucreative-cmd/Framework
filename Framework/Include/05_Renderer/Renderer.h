#ifndef RENDERER_H
#define RENDERER_H

typedef struct Renderer Renderer;

Renderer* createRenderer(const size_t _width, const size_t _height);
void* destroyRenderer(Renderer** _wptrRenderer);

int draw(Renderer* _ptrRenderer, size_t _bufferWidth, size_t _bufferHeight);

#endif /* RENDERER_H */