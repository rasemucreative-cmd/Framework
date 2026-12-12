/**
 * @file Timer.h
 * @author Rasemu
 * @brief ゲーム内時間管理
 * @version 0.1.0
 * @date 2026-09-28
 * @par 変更履歴
 *      - 2026-10-06: getElapseTimeを追加
 * @copyright Copyright (c) 2026
 */

#ifndef __TIMER_H__
#define __TIMER_H__

/**
 * @brief ゲーム時間管理構造体
 * @{
 */
struct Timer; /**!< タイマーの基本型 */
typedef struct Timer GameTimer; /**!< Timerのエイリアス */
typedef struct Timer *PtrGameTimer;/**!< GameTimerへのポインタ */
typedef struct Timer **WPtrGameTimer; /**!< PtrGameTimerへのポインタ */


PtrGameTimer createGameTimer(void);
void deleteGameTimer(PtrGameTimer);


/* API Update */
int updateTimer(PtrGameTimer);
double getDeltaTime(PtrGameTimer);
double getElapsedTimer(PtrGameTimer);

/* API FPS Management */
double getFPSTimer(PtrGameTimer);
double getFrameRate(PtrGameTimer);

/* Fixed Timestep Management */
int hasFixedUpdate(PtrGameTimer);
int consumeFixedUpdate(PtrGameTimer);

/* Getter */
double getFixedDeltaTime(PtrGameTimer);
double getFixedElapsedTime(PtrGameTimer);
double getInterpolationAlpha(PtrGameTimer);
double getAccumulator(PtrGameTimer);

#ifdef TIMER_TEST
void setTimerTestCurrentTime(double _time);
#endif

#endif
