#ifndef __SCENELIFECYCLE_H__
#define __SCENELIFECYCLE_H__

#include <SceneDefinition.h>

int SceneLifecycle_Initialize(
    const SceneDefinition* _cptrScene
);

int SceneLifecycle_Update(
    const SceneDefinition* _cptrScene,
    const SceneContext* _cptrContext,
    double _deltaTime,
    double _elapsedTime
);

int SceneLifecycle_Exit(
    const SceneDefinition* _cptrScene
);

#endif