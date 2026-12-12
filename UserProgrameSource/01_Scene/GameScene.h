#ifndef __GAMESCENE_H__
#define __GAMESCENE_H__

#include <SceneContext.h>

int GameScene_Initialize(void);
int GameScene_Update(const SceneContext* _cptrContext, double deltaTime, double elapsedTime);
int GameScene_Exit(void);

#endif /* __GAMESCENE_H__ */