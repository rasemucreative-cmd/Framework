/**
 * @file SafeMemory.h
 * @author rasemu
 * @brief addtogroup SafeMemory
 * @brief メモリを安全に確保するための関数の宣言
 * @version 0.2
 * @date 2026-10-03
 * @par 変更履歴:
 *      - 2026-10-03: 新規作成
 *      - 2026-10-04: SafeFree関数の修正
 *
 * @copyright Copyright (c) 2026
 *
 */
#ifndef SAFE_MEMORY_H
#define SAFE_MEMORY_H

#include <stddef.h>

/**
 * @brief メモリを安全に確保するための関数です
 *
 * @param[in] _size 確保するメモリのサイズ
 * @param[in] _cptrFileName ファイル名
 * @param[in] _lineNumber 行番号
 * @return void* 確保したメモリのアドレス
 */
void* SafeMalloc(size_t _size, const char* _cptrFileName, const int _lineNumber);

/**
 * @brief 管理対象のメモリを解放する関数です
 *
 * @param[in] _ptr 解放するメモリのアドレス
 * @retval 0: 成功
 * @retval 1: NULLポインタ
 * @retval 2: 管理対象外
 * @retval -1: 管理情報のリセット失敗
 */
int SafeFree(void *_ptr);

/**
 * @brief SafeFreeで解放されなかったメモリを検出して解放する
 *
 * @retval  0: 未解放メモリなし
 * @retval  1: 未解放メモリを検出して解放した
 * @retval -1: 管理情報のリセットエラー
 */
int SafeFreeCheck(void);

#endif /* __SAFEMEMORY_H__ */
