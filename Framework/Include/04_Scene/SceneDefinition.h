#ifndef __SCENEDIFINITION__
#define __SCENEDIFINITION__

#include <SceneContext.h>

/** @brief SceneDefinitionの構造体*/
typedef struct SceneDefinition{
  const char* name;
  /** @brief 初期化関数 */
  int (*Initialize)(void);

  /** @brief 更新関数 */
  int (*Update)(const SceneContext* _cptrSceneContext, const double _cdeltaTime, const double _celapsedTime);

  /** @brief 終了関数 */
  int (*Exit)(void);

} SceneDefinition;

#endif