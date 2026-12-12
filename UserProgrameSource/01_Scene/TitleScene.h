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
#include <SceneContext.h>

int TitleScene_Initialize(void);
int TitleScene_Update(const SceneContext* _ptrScene, double _deltaTime, double _elapceTime);
int TitleScene_Exit(void);

#endif /* __TITLESCENE_H__ */

