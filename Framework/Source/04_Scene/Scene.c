#include <stdlib.h>
#include "Scene.h"
#include "../00_Common/common.h"
#include <SceneEntry.h>
#include <SceneDefinition.h>

SceneDefinition* gPtrSceneDefinition = NULL;

SceneDefinition** GameInitialize(){
    int result = SceneInitialize(&gPtrSceneDefinition);
    CUSTOM_ASSERT(result != 0,"SceneInitialzeで初期化に失敗しました。");
    CUSTOM_ASSERT(gPtrSceneDefinition == NULL,"gPtrSceneFunctionsを初期化出来ませんでした。");
    return &gPtrSceneDefinition;
}

SceneDefinition **SceneUpdate(SceneDefinition** _wptrScene,
    double _dDeltaTime, double _dElapsedTime)
{
    return _wptrScene;
}

int SceneInitialize(SceneDefinition ** _wptrInisializeScene)
{
    if(_wptrInisializeScene == NULL) return 1;
    if(*_wptrInisializeScene == NULL) return 1;
    const SceneDefinition* ptrInisializeScene = SceneEntry_GetStartupScene();
    if(ptrInisializeScene == NULL) return -1;
    *_wptrInisializeScene = (SceneDefinition*)ptrInisializeScene;
    return 0;
}