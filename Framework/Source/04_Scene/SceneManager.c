#include <stddef.h>
#include <stdio.h>
#include <SceneManager.h>
#include <SceneEntry.h>

static const SceneDefinition* gCurrentScene = NULL;
static const SceneDefinition* gNextScene = NULL;
static const SceneContext gContext = {
    .RequestChange = SceneManager_RequestChange
};

static int gIsChangeRequested = 0;
static int gIsInitialize = 0;

const SceneContext* getSceneContext(void){
    return &gContext;
}

int SceneManager_Initialize(
    const SceneDefinition* _cptrStartupScene
){
    if(gIsInitialize != 0){
        return 2;
    }

    if(_cptrStartupScene == NULL){
        puts("最初のシーンが指定されていません。");
        return 1;
    }

    gCurrentScene = _cptrStartupScene;
    gNextScene = NULL;
    gIsChangeRequested = 0;
    gIsInitialize = 1;

    return 0;
}

static int SceneManagerRequestChangeInternal(
    const SceneDefinition* _cptrNextScene
){
    if(_cptrNextScene == NULL){
        return 1;
    }

    if(gIsChangeRequested != 0){
        puts("すでにシーン遷移が要求されています。");
        return 2;
    }

    gNextScene = _cptrNextScene;
    gIsChangeRequested = 1;

    return 0;
}

int SceneManager_RequestChange(const char* _cptrName){
    if(gIsInitialize == 0){
        puts("SceneManagerの初期化が終わっていません。");
        return 3;
    }

    if(_cptrName == NULL){
        puts("SceneEntry_Findで指定するシーン名が設定されていません。");
        return 1;
    }

    const SceneDefinition* cptrNextScene = SceneEntry_Find(_cptrName);

    if(cptrNextScene == NULL){
        puts("指定されたシーンが見つかりません。");
        return 2;
    }
    return SceneManagerRequestChangeInternal(cptrNextScene);
}

const SceneDefinition* SceneManager_GetCurrent(void){
    return gCurrentScene;
}

int SceneManager_HasChangeRequest(void){
    return gIsChangeRequested;
}

int SceneManager_CommitChange(void){

    if(gIsChangeRequested == 0) return 1;
    if(gIsChangeRequested == 0 || gNextScene == NULL) return 2;

    gCurrentScene = gNextScene;
    gNextScene = NULL;
    gIsChangeRequested = 0;

    return 0;
}

void SceneManager_Shutdown(void){
    gCurrentScene = NULL;
    gNextScene = NULL;

    gIsChangeRequested = 0;
    gIsInitialize = 0;

    return;
}