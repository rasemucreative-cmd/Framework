/**
 * @file GameLoop.c
 * @author RasemuCreative
 * @brief ゲームの進行を管理する
 * @version 0.1.0
 * @date 2026-09-27
 * @copyright Copyright (c) 2026
 */
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <conio.h>

#include <GameLoop.h>
#include <Common.h>
#include <Application.h>
#include <Scene.h>
#include <SceneDefinition.h>
#include <Timer.h>

//#define FRAMECOUNT_MAX (5000) /**< debug フレームをカウント (GameLoopが機能しているか確認) */

SceneDefinition* gCurrentScene = NULL;
SceneDefinition* gNextScene = NULL;

/**
 * @fn initialize
 * @brief このフレームワークで利用されるApplication以外のAPIの初期化をする
 * @return (1:初期化成功/0:初期化失敗)
 */
int initialize(){
    gCurrentScene = *GameInitialize();
    if(gCurrentScene == NULL) { return 0; }
    return 1;
}

void gameLoop(struct Application* _ptrApplication)
{
    CUSTOM_ASSERT(_ptrApplication == NULL,"Applicationの実体がありません");

    int result = initialize();
    if(result != 1) return;

    long frameCount = 0;
    PtrGameTimer ptrTimer = applicationGetGameTimer(_ptrApplication);

    while(applicationNoticedIsRunning(_ptrApplication)){
        ++frameCount;

        if(_kbhit()){
            if(_getch() == 27){
                applicationNoticeShutdown(_ptrApplication);
            }
        }

        updateTimer(ptrTimer);

        while(hasFixedUpdate(ptrTimer)){
            if(!consumeFixedUpdate(ptrTimer)) break;
            double timerResult = getFPSTimer(ptrTimer);
            if(timerResult >= 60.0){
                frameCount = 0;
                printf("FPS: %.08lf\n",timerResult);
            }
        }
        system("cls");
    }
}
