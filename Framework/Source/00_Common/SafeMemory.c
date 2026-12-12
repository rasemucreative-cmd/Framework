/**
 * @file SafeMemory.c
 * @author rasemu
 * @brief メモリを安全に確保するための関数の実装です
 * @version 0.2
 * @date 2026-10-03
 * @par 変更履歴:
 *      - 2026-10-03: 新規作成
 *      - 2026-10-04: SafeFree関数の修正
 *
 * @copyright Copyright (c) 2026
 *
 */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "SafeMemory.h"

#define POINTERPOOLS_LENGTH (5000)

typedef struct _PointerPools
{
    void* dataInfo;       //!< pointarPoolでデータのアドレスを保持する
    char* _cptrFileName;  //!< データを確保したファイル名
    int lineNumber;       //!< データを確保した行番号
    unsigned char isUsed; //!< ポインタプールのこの要素をを使用しているかどうか
                          //!< 0:使用していない / 1:使用している
} PointerPools;

/** @brief ポインタプール */
static PointerPools gPointerPoolInfo[POINTERPOOLS_LENGTH] = { 0 };

static int SafeParameterReset(PointerPools* _ptrPools);

/**
 * @brief メモリを安全に確保する関数です
 *
 * @param _size 確保するメモリのサイズ
 * @param _cptrFileName ファイル名
 * @param lineNumber 行番号
 * @return void* 確保したメモリのアドレス
 */
void* SafeMalloc(size_t _size, const char* _cptrFileName, const int lineNumber) {

    if(_size == 0 || _cptrFileName == NULL) return NULL;

    PointerPools* pool = NULL;
    size_t index = 0;

    for(; index < POINTERPOOLS_LENGTH; ++index){
        if(gPointerPoolInfo[index].isUsed == 0){
            pool = &gPointerPoolInfo[index];
            break;
        }
    }

    if(pool == NULL){
        fputs("SafeMalloc: pointer pool is full.",stderr);
        return NULL;
    }

    void* dataInfo = malloc(_size);
    if(dataInfo == NULL){
        fputs("SafeMalloc: memory allocation failed.\n", stderr);
        return NULL;
    }

    size_t countStringLength = strlen(_cptrFileName) + 1;

    pool->_cptrFileName = malloc(countStringLength);

    if(pool->_cptrFileName == NULL){
        free(dataInfo);
        return NULL;
    }

    memcpy(
        pool->_cptrFileName,
        _cptrFileName,
        countStringLength
    );

    pool->dataInfo = dataInfo;
    pool->lineNumber = lineNumber;
    pool->isUsed = 1;

    return dataInfo;
}

/**
 * @brief メモリを安全に解放する関数です
 *
 * @param _ptrUserData 解放するメモリのアドレスを指すポインタ
 *
 * @retval  0:正常終了
 * @retval  1:NULLポインタ
 * @retval  2:管理対象外
 * @retval -1:管理情報のリセット失敗
 */
int SafeFree(void *_ptrUserData)
{
    if(_ptrUserData == NULL){
        fputs("SafeFree: _ptrUserData == NULL",stderr);
        return 1;
    }

    for(size_t index = 0; index < POINTERPOOLS_LENGTH; ++index){

        PointerPools* pool = &gPointerPoolInfo[index];

        if(pool->isUsed == 0) continue;


        if(pool->dataInfo == _ptrUserData){
            if(SafeParameterReset(pool) != 0){
                return -1;
            }
            return 0;
        }
    }

    fputs("SafeFree: pointer not found in pool.",stderr);
    return 2;
}

static int SafeParameterReset(PointerPools* _ptrDest){

    if(_ptrDest == NULL){
        return -1;
    }

    free(_ptrDest->dataInfo);
    free(_ptrDest->_cptrFileName);

    _ptrDest->dataInfo = NULL;
    _ptrDest->_cptrFileName = NULL;
    _ptrDest->lineNumber = 0;
    _ptrDest->isUsed = 0;

    return 0;
}

/**
 * @brief SafeFreeで解放しきれなかったかつgPointerPoolInfoにまだオブジェクトが残っている
 * オブジェクトを解放する
 *
 * @return 0:gPointerPoolInfoに残っていたオブジェクトを解放/0以外:問題発生
 */
int SafeFreeCheck(void) {

    int hasLeaks = 0;
    int hasError = 0;

    for(size_t index = 0; index < POINTERPOOLS_LENGTH; ++index) {

        PointerPools* pool = &gPointerPoolInfo[index];

        if(pool->isUsed == 0) continue;

        hasLeaks = 1;
        fprintf(
            stderr,
            "Memory leak detected:\n"
            "  File: %s\n"
            "  Line: %d\n",
            pool->_cptrFileName != NULL
                ? pool->_cptrFileName
                : "(unknown)",
            pool->lineNumber
        );

        if(SafeParameterReset(pool) != 0) {
            fputs("SafeFreeCheck: parameter reset failed.\n",stderr);
            hasError = 1;
        }
    }

    if(hasError != 0) return -1;
    if(hasLeaks != 0){
        fputs(
            "SafeFreeCheck: remaining allocations were released.\n",
            stderr
        );
        return 1;
    }

    fputs("残っていたオブジェクトを無事解放しました。\n",stderr);
    return 0;
}
