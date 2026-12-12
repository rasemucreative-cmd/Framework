/**
 * @file Timer.c
 * @author Rasemu
 * @brief ゲーム内時間管理
 * @version 0.1.0
 * @date 2026-09-28
 * @copyright Copyright (c) 2026
 */

#include <time.h>

#include "../../Include/03_Timer/Timer.h"
#include <Common.h>

#define TIMER_TARGET_FPS (60.0)
#define TIMER_TARGET_FRAME_TIME (1.0 / TIMER_TARGET_FPS)
#define TIMER_FIXED_DELTA_TIME (1.0 / 60.0)

/**
 * @struct Timer
 * @brief ゲーム時間の管理用構造体
 *
 */
struct Timer{
    /* 実時間管理 */
    double deltaTime;
    double elapsedTime;
    double previousTime;

    /* FPS計測 */
    double fps;
    double frameRate;
    double fpsTimer;
    unsigned long frameCount;

    /* 固定タイムステップ */
    double accumulator;
    double fixedDeltaTime;
    double fixedElapsedTime;

    /* 初期状態 */
    int isInitialize;
};

#ifdef TIMER_TEST
static double g_testCurrentTime = 0.0;

void setTimerTestCurrentTime(double _time)
{
    g_testCurrentTime = _time;
}
#endif

double getCurrentTime(void);
void updateFPS(PtrGameTimer _ptrTimer, double _currentTime);

void initializeGameTimer(PtrGameTimer _ptrTimer){
    CUSTOM_ASSERT(_ptrTimer == NULL,"タイマーのアドレスが不正です。");

    _ptrTimer->deltaTime = 0.0;
    _ptrTimer->elapsedTime = 0.0;
    _ptrTimer->fps = 0.0;
    _ptrTimer->frameRate = 0.0;
    _ptrTimer->frameCount = 0;
    _ptrTimer->previousTime = 0;
    _ptrTimer->fpsTimer = 0;
    _ptrTimer->accumulator = 0;
    _ptrTimer->fixedDeltaTime = TIMER_FIXED_DELTA_TIME;
    _ptrTimer->fixedElapsedTime = 0;
    _ptrTimer->isInitialize = 0;

}

PtrGameTimer createGameTimer(void)
{
    PtrGameTimer ptrTime = NULL;
    ptrTime = SafeMalloc(sizeof(struct Timer),__FILE__,__LINE__);

    CUSTOM_ASSERT(ptrTime == NULL,"ptrTimeの生成に失敗しました")

    initializeGameTimer(ptrTime);
    return ptrTime;
}

void deleteGameTimer(PtrGameTimer _ptrTimer){
    CUSTOM_ASSERT(_ptrTimer == NULL, "_ptrTimerはどこのアドレスも指していません。");
    switch(SafeFree(_ptrTimer)){
    case 0: LOGSYSTEM(LOG_LEVEL_INFO,"Timerのメモリの解放に成功しました。") break;
    case 1: LOGSYSTEM(LOG_LEVEL_ERROR,"解放しようとしたポインタはNULLでした。"); break;
    case 2: LOGSYSTEM(LOG_LEVEL_ERROR,"渡されたポインタのアドレスは管理対象外です"); break;
    default:
        LOGSYSTEM(LOG_LEVEL_ERROR, "Timerのメモリ解放に失敗しました。");
        break;
    }
}

int updateTimer(PtrGameTimer _ptrTimer){
    if(_ptrTimer == NULL) return 0;

    double currentTime = getCurrentTime();

    if(currentTime < 0.0) return 0;

    if(!_ptrTimer->isInitialize){
        _ptrTimer->previousTime = currentTime;
        _ptrTimer->fpsTimer = currentTime;
        _ptrTimer->isInitialize = 1;

        return 1;
    }

    if (currentTime < _ptrTimer->previousTime) {
        return 0;
    }
    _ptrTimer->deltaTime = currentTime - _ptrTimer->previousTime;
    _ptrTimer->previousTime = currentTime;

    _ptrTimer->elapsedTime += _ptrTimer->deltaTime;
    _ptrTimer->accumulator += _ptrTimer->deltaTime;

    updateFPS(_ptrTimer,currentTime);

    return 1;
}

double getCurrentTime(void){
#ifdef TIMER_TEST
    return g_testCurrentTime;
#else
    struct timespec _timespec;
    if(timespec_get(&_timespec, TIME_UTC) != TIME_UTC) return -1.0;

    return (double) _timespec.tv_sec +
           (double) _timespec.tv_nsec / 1000000000.0;
#endif
}

int hasFixedUpdate(PtrGameTimer _ptrTimer){
    if(_ptrTimer == NULL) return 0;
    return _ptrTimer->accumulator >= _ptrTimer->fixedDeltaTime;
}

int consumeFixedUpdate(PtrGameTimer _ptrTimer){
    if(_ptrTimer == NULL) return 0;
    if(!hasFixedUpdate(_ptrTimer)) return 0;
    _ptrTimer->accumulator -= _ptrTimer->fixedDeltaTime;
    _ptrTimer->fixedElapsedTime += _ptrTimer->fixedDeltaTime;
    return 1;
}

void updateFPS(PtrGameTimer _ptrTimer, double _currentTime){

    ++(_ptrTimer->frameCount);

    double fpsElapsed = _currentTime - _ptrTimer->fpsTimer;

    if(fpsElapsed >= 1.0){
        _ptrTimer->fps = _ptrTimer->frameCount / fpsElapsed;
        _ptrTimer->frameRate = fpsElapsed / _ptrTimer->frameCount;
        _ptrTimer->frameCount = 0;
        _ptrTimer->fpsTimer = _currentTime;
    }
}

double getInterpolationAlpha(PtrGameTimer _ptrTimer){
    if(_ptrTimer == NULL) return 0.0;
    if(_ptrTimer->fixedDeltaTime <= 0.0) return 0.0;
    return _ptrTimer->accumulator / _ptrTimer->fixedDeltaTime;
}

double getAccumulator(PtrGameTimer _ptrTimer)
{
    if(_ptrTimer == NULL) return 0.0;
    return _ptrTimer->accumulator;
}

double getFixedElapsedTime(PtrGameTimer _ptrTimer){
    if(_ptrTimer == NULL) return 0.0;
    return _ptrTimer->fixedElapsedTime;
}

double getFixedDeltaTime(PtrGameTimer _ptrTimer){
    if(_ptrTimer == NULL) return 0.0;
    return _ptrTimer->fixedDeltaTime;
}

double getElapsedTimer(PtrGameTimer _ptrTimer){
    if(_ptrTimer == NULL) return 0.0;
    return _ptrTimer->elapsedTime;
}

double getDeltaTime(PtrGameTimer _ptrTimer){
    if(_ptrTimer == NULL) return 0.0;
    return _ptrTimer->deltaTime;
}

double getFPSTimer(PtrGameTimer _ptrTimer){
    if(_ptrTimer == NULL) return 0.0;
    return _ptrTimer->fps;
}

double getFrameRate(PtrGameTimer _ptrTimer){
    if(_ptrTimer == NULL) return 0.0;
    return _ptrTimer->frameRate;
}