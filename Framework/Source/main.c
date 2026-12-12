/**
 * @file main.c
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2026-10-08
 * @copyright Copyright (c) 2026
 */

/**
 * @note テスト開発が終わり次第削除
 */
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

/**
 * @note テスト開発が終わり次第削除
 */
#if _DEBUG || DEBUG
#undef malloc
#undef free
#define malloc(s) _malloc_dbg((s),_NORMAL_BLOCK,__FILE__,__LINE__)
#define free(p) _free_dbg((p),_NORMAL_BLOCK)
#else
#define malloc(s)
#define free(p)
#endif


#include <stdio.h>
#include <Application.h>
#include <SceneManager.h>
#include <SceneContext.h>

int main(int _argCount, char** _wptrArgList){
/**
 * @note テスト開発が終わり次第削除
 */
#if _DEBUG | DEBUG
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif


    printf("Hello, from Framework!\n");
    PtrApplication ptrApplication = NULL;
    applicationInitialize(&ptrApplication);
    applicationRun(ptrApplication);
    applicationShutdown(&ptrApplication);
    printf("アプリケーション実装完了。おめでとう！！\n");
    return 0;
}
