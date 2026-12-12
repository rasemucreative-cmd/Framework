/**
 * @file TitleScene.c
 * @author rasemu
 * @brief ゲーム時間計測兼制御
 * @version 0.1
 * @date 2026-10-06
 * @par 変更履歴
 *      - 2026-10-06: テスト用の構造体とユーザーデータを復元できるかテストする
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include <stdio.h>
#include <conio.h>
#include "TitleScene.h"
//#include <Common.h>

 /* Initialze */
 int TitleScene_Initialize(void){
     puts("TitleScene_Initialize");
     return 0;
 }

 /* Update */
 int TitleScene_Update(
    const SceneContext* _cptrContext,
    double _deltaTime,
    double _elapsedTime
){
     puts("TitleScene_Update");
     if(_cptrContext == NULL){
        return 1;
     }
     if(_kbhit()){
        char key = _getch();
        if(key == 'c'){
            int result = _cptrContext->RequestChange("GameScene");
            printf("Context Error RequestChange Return value: %d\n",result);
            if(result != 0)
            {
                return 2;
            }
        }
     }

     return 0;
}

 /* Exit */
 int TitleScene_Exit(void){
     puts("TitleScene_Exit");
     return 0;
 }