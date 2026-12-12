#include <stddef.h>
#include <SceneDefinition.h>
#include <SceneContext.h>

int SceneLifecycle_Initialize(const SceneDefinition* _cptrScene){
    if(_cptrScene == NULL || _cptrScene->Initialize == NULL){
        return 1;
    }

    return _cptrScene->Initialize();
}

int SceneLifecycle_Update(
    const SceneDefinition* _cptrScene,
    const SceneContext* _cptrContext,
    double _deltaTime,
    double _elapsedTime
){
    if(_cptrScene == NULL ||
    _cptrContext == NULL ||
    _cptrScene->Update == NULL){
        return 1;
    }

    return _cptrScene->Update(
        _cptrContext,
        _deltaTime,
        _elapsedTime
    );
}

int SceneLifecycle_Exit(
    const SceneDefinition* _cptrScene
){
    if(_cptrScene == NULL || _cptrScene->Exit == NULL){
        return 1;
    }

    return _cptrScene->Exit();
}
