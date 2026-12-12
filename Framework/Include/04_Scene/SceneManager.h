#ifndef __SCENEMANAGER_H__
#define __SCENEMANAGER_H__

#include <SceneDefinition.h>
#include <SceneContext.h>

const SceneContext* getSceneContext(void);

int SceneManager_Initialize(
    const SceneDefinition* _cptrStartupScene
);

int SceneManager_RequestChange(
    const char* _cptrName
);

const SceneDefinition* SceneManager_GetCurrent(void);

int SceneManager_HasChangeRequest(void);

int SceneManager_CommitChange(void);

void SceneManager_Shutdown(void);

#endif
