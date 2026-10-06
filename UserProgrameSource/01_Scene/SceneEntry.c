/**
 * @file Scene.c
 * @author Rasemu
 * @brief シーン処理とシーン構造体
 * @note ユーザーがシーン構造体のフォーマットに沿って自由に処理を実装して
 *       各シーン関数を設定できる
 * 
 * @version 0.1.0
 * @date 2026-09-29
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include <stdlib.h>

#include "../../Framework/00_Common/Common.h"
#include "../../Framework/04_Scene/Scene.h"
#include "TitleScene.h"

int SceneInitialize(WPtrSceneFunctions _wptrSceneFunctions){

    *_wptrSceneFunctions = SafeMalloc(sizeof(struct Functions),__FILE__,__LINE__);
    CUSTOM_ASSERT((*_wptrSceneFunctions) == NULL, "SceneFunctionsの生成に失敗しました");
    (*_wptrSceneFunctions)->onInitialize = titleInitialize;
    (*_wptrSceneFunctions)->onUpdate = titleUpdate;
    (*_wptrSceneFunctions)->onExit = titleExit;
    (*_wptrSceneFunctions)->vprtUserData = NULL;
    int result = (*_wptrSceneFunctions)->onInitialize(*_wptrSceneFunctions);

    return result;
}

PtrSceneFunctions SceneUpdate(PtrSceneFunctions _ptrSceneFunctions, double _deltaTime, double _elapcedTime)
{
    return _ptrSceneFunctions->onUpdate(_ptrSceneFunctions,_deltaTime,_elapcedTime);
}

int SceneExit(WPtrSceneFunctions _wptrSceneFunctions)
{
    int result = (*_wptrSceneFunctions)->onExit(*_wptrSceneFunctions);
    SafeFree((*_wptrSceneFunctions));
    return result;
}
