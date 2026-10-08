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
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "Common.h"
#include "SafeMemory.h"

int SafeParameterReset(PointerPools* _ptrPools);

#define POINTERPOOLS_LENGTH (10)

typedef struct _PointerPools
{
    void* dataInfo; //!< pointarPoolでデータのアドレスを保持する
    char* _cptrFileName; //!< データを確保したファイル名
    int lineNumber; //!< データを確保した行番号
    unsigned char isUsed; //!< ポインタプールのこの要素をを使用しているかどうか
                          //!< 0:使用していない / 1:使用している
} PointerPools;

/** @brief ポインタプール */
PointerPools gPointerPoolInfo[POINTERPOOLS_LENGTH] = { 0 };

/**
 * @brief メモリを安全に確保する関数です
 * 
 * @param _size 確保するメモリのサイズ
 * @param _cptrFileName ファイル名
 * @param lineNumber 行番号
 * @return void* 確保したメモリのアドレス
 */
void* SafeMalloc(unsigned long long _size, const char* _cptrFileName, int lineNumber) {
    PointerPools* pool = NULL;
    for(long index = 0; index < POINTERPOOLS_LENGTH; ++index){
        pool = &gPointerPoolInfo[index];
        if(pool->isUsed == 0) { break; }
    }

    void* ptr = malloc(_size);
    if (ptr == NULL) {  
        fprintf(stderr, "Memory allocation failed in file %s at line %d\n", _cptrFileName, lineNumber);
        return NULL;
    }

    SafeParameterReset(pool);
    unsigned long long countStringLength = strlen(_cptrFileName) + 1;
    pool->dataInfo = ptr;
    //memcpy(pool->_cptrFileName,_cptrFileName,countStringLength);
    pool->_cptrFileName = malloc(countStringLength);
    if(pool->_cptrFileName == NULL){
        free(ptr);
        ptr = NULL;
        return ptr;
    }
    strcpy_s((pool->_cptrFileName),countStringLength,_cptrFileName);
    pool->lineNumber = lineNumber;
    pool->isUsed = 1;
    return ptr;
}

/**
 * @brief メモリを安全に解放する関数です
 * 
 * @param ptr 解放するメモリのアドレスを指すポインタのアドレス
 * 
 */
void SafeFree(void **_wvptrUserData)
{
    if(_wvptrUserData == NULL){
        puts("SafeFree: _wvptrUserData == NULL");
        return;
    }

    if(*_wvptrUserData == NULL){
        puts("SafeFree: *_wvptrUserData == NULL");
        return;
    }

    for(long index = 0; index < POINTERPOOLS_LENGTH; ++index){

        PointerPools* pool = &gPointerPoolInfo[index];
        unsigned char isUserDataFree = 0;
        unsigned char isStringDataFree = 0;

        if(pool->isUsed == 0) { continue; }

        if(pool->_cptrFileName != NULL){
            free(pool->_cptrFileName);
            pool->_cptrFileName = NULL;
            isStringDataFree = 1;
        }

        if(pool->dataInfo == *_wvptrUserData){
            free(pool->dataInfo);
            *_wvptrUserData = NULL;
            SafeParameterReset(pool);
            return;
        }
    }
    puts("SafeFree: pointer not found in pool.");
    return;
}

int SafeParameterReset(PointerPools* _ptrDest){
    if(_ptrDest == NULL) { return (unsigned char)(~0U); }
    if(_ptrDest->_cptrFileName != NULL) {
        free(_ptrDest->_cptrFileName);
        _ptrDest->_cptrFileName = NULL;
    }
    _ptrDest->dataInfo = NULL;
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
unsigned char SafeFreeCheck() {
    unsigned char result = 0;
    for(long index = 0; index < POINTERPOOLS_LENGTH; ++index) {
        PointerPools* pool = &gPointerPoolInfo[index];
        if(pool->isUsed == 0) {
            continue;
        }

        if(pool->dataInfo != NULL) {
            free(pool->dataInfo);
            pool->dataInfo = NULL;
        }

        result = SafeParameterReset(pool);
        if(result == ((unsigned char)(~0U))) { 
            puts("pool自体がNULLでパラメータをリセットできませんでした。\n");   
            return result;
         }
    }
    puts("残っていたオブジェクトを無事解放しました。\n");
    return result;   
}