/**
 * @file    Application.h
 * @brief   Frameworkの核の部分
 * @note    Applicationの実装はここでで実装
 * @author  RasemuCreative
 * @date    2026-09-26
 * @version 0.1.0
 */

#include <Common.h>
#include <SafeMemory.h>

#include <Application.h>
#include <GameLoop.h>
#include <Timer.h>

/**
 * @brief ゲームの継続/終了
 * @{
 */
#define APPLICATION_RUNNING  (1) /**< ループを続ける. */
#define APPLICATION_SHUTDOWN (0) /**< ループを抜ける. */
/**
 * @}
 *
 */

/**
 * @struct Application
 * @brief ゲーム内時間とゲームループの通知保持
 *        (今後拡張予定)
 */
struct Application{

    PtrGameTimer ptrTimer;
    /**
     * @brief 終了条件フラグ(1なら継続/0なら終了)
     */
    unsigned char isRunning : 1;
};

void applicationInitialize(WPtrApplication _wptrApplication)
{
    CUSTOM_ASSERT(*_wptrApplication != NULL,"すでにこのポインタ変数は実体を持っています。");
    *_wptrApplication = SafeMalloc(sizeof(struct Application),__FILE__,__LINE__);
    CUSTOM_ASSERT(*_wptrApplication == NULL,"メモリの確保に失敗しました。");

    (*_wptrApplication)->ptrTimer = createGameTimer();
    (*_wptrApplication)->isRunning = APPLICATION_RUNNING;
}

unsigned char applicationNoticedIsRunning(PtrApplication _ptrApplication){
    CUSTOM_ASSERT(_ptrApplication == NULL,"Applicationに実体がありません。");
    return _ptrApplication->isRunning;
}

void applicationRun(PtrApplication _ptrApplication)
{
    CUSTOM_ASSERT(_ptrApplication == NULL, "Applicationに実体がありません。");
    gameLoop(_ptrApplication);
}

void applicationShutdown(WPtrApplication _wptrApplication)
{
    CUSTOM_ASSERT((*_wptrApplication) == NULL,"Applicationポインタ変数に実体がありません。");

    SafeFree(*_wptrApplication);
    *_wptrApplication = NULL;

    SafeFreeCheck();
}

void applicationNoticeShutdown(PtrApplication _ptrApplication)
{
    CUSTOM_ASSERT(_ptrApplication == NULL, "Applicationに実体がありません。");
    _ptrApplication->isRunning = APPLICATION_SHUTDOWN;
}

PtrGameTimer applicationGetGameTimer(PtrApplication _ptrApplication)
{
    return _ptrApplication->ptrTimer;
}
