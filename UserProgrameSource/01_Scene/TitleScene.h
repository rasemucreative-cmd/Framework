/**
 * @file TitleScene.h
 * @author rasemu
 * @brief ゲーム時間計測兼制御
 * @version 0.1
 * @date 2026-10-06
 * @par 変更履歴
 *      - 2026-10-06: 各定義している関数の引数の最初にPtrSceneFunctionsを追加
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#ifndef __TITLESCENE_H__
#define __TITLESCENE_H__
#include "../../Framework/04_Scene/Scene.h"
#include "../../Framework/00_Common/Common.h"

int titleInitialize(PtrSceneFunctions _ptrScene);
PtrSceneFunctions titleUpdate(PtrSceneFunctions _ptrScene, double _deltaTime, double _elapceTime);
int titleExit(PtrSceneFunctions _ptrScene);

#endif /* __TITLESCENE_H__ */

