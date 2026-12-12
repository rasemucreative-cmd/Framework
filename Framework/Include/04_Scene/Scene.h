/**
 * @file Scene.h
 * @author Rasemu
 * @brief シーン処理とシーン構造体
 * @version 0.1
 * @date 2026-09-29
 * @copyright Copyright (c) 2026
 */
#ifndef __SCENE_H__
#define __SCENE_H__

#include <SceneDefinition.h>

SceneDefinition** GameInitialize();

/**
 * @brief シーンの更新とシーン遷移担当
 * @param[in] PtrSceneFunctions シーンの関数ポインタをSceneFunctionsから呼び出す
 * @param[in] _deltaTime 直前のフレームから現在のフレームまでに経過した時間（秒）のこと
 * @param[in] _elapcedTime 経過時間
 * @return PtrSceneFunctions 次のシーンポインタへ
 */
SceneDefinition** SceneUpdate(SceneDefinition** _wptrScene, double _dDeltaTime, double _dElapsedTime);

/**
 * @brief SceneFunctionsが持つ初期化関数を呼び出し自身の構造体を初期化
 * @param[in,out] WPtrSceneFunctions 初期化メンバの呼び出し
 * @param[in] void* SceneFunctionsが持つユーザーデータ
 * @return int (0:成功/0以外：失敗)
 */
int SceneInitialize(SceneDefinition** _wptrSceneDefinition);

/**
 * @brief SceneFunctionsが持つ解放処理関数を呼び出し自身の構造体の内容を削除する
 * @param[in] PtrSceneFunctions 終了処理メンバの呼び出し
 * @return int (0:成功/0以外：失敗)
 */
int SceneExit(SceneDefinition**);

#endif