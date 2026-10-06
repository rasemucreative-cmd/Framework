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
#include "TitleScene.h"
#include "../../Framework/00_Common/Common.h"

typedef struct _TestStruct{
    char* message;
    unsigned ID;
    int value;
}TestStruct;

int titleInitialize(PtrSceneFunctions _ptrScene)
{
    TestStruct* testStructData = NULL;
    testStructData = (TestStruct*)SafeMalloc(sizeof(TestStruct),__FILE__,__LINE__);
    
    testStructData->message = "Hello World!!";
    testStructData->ID = 1000;
    testStructData->value = 4025;
    if(_ptrScene->vprtUserData == NULL) { _ptrScene->vprtUserData = SafeMalloc(sizeof(TypeData),__FILE__,__LINE__);}
    _ptrScene->vprtUserData->this = ((void*)testStructData);
    _ptrScene->vprtUserData->typeID = TYPE_ID(struct _TestStruct);

    printf("Titleの初期化です。\n");
    return 0;
}

PtrSceneFunctions titleUpdate(PtrSceneFunctions _ptrScene,double _deltaTime, double _elapceTime)
{
    TestStruct* testStructData = NULL;
    SAFE_POINTER_CAST(_ptrScene->vprtUserData,testStructData,TestStruct*);
    puts("Titleの更新です。");
    printf("Address:0x%08p,ID:%08u,Message:%s,Value:%08d\n",testStructData,testStructData->ID,
                                    testStructData->message,testStructData->value);
    return NULL;
}

int titleExit(PtrSceneFunctions _ptrScene)
{
    printf("Titleの終了です。\n");
    return 0;
}
