#ifndef __SCENECONTEXT_H__
#define __SCENECONTEXT_H__

typedef struct SceneContext{
    int (*RequestChange)(const char* _sceneName);
}SceneContext;

#endif /** __SCENECONTEXT_H__ */