/**
 * @file castDefines.h
 * @author rasemu
 * @brief データを安全に変換するためのマクロ関数や変換関数です
 * @version 0.1
 * @date 2026-10-01
 * @par 変更履歴:
 *     - 2026-10-01: 新規作成
 *     - 2026-10-02: convertEndian関数の実装
 *     - 2026-10-03: TYPE_DATA_INITIALIZEマクロの実装
 *     - 2026-10-04: SAFE_CASTマクロの実装
 *                   TYPE_IDマクロの実装
 *                   STRINGFYマクロの実装
 *                   convertEndian関数の修正
 *
 * @copyright Copyright (c) 2026
 *
 */
#ifndef __CASTDEFINES_H__
#define __CASTDEFINES_H__

#include "LogSystem.h"
#include <stdint.h>

/**
 * @brief - ユーザーが定義した情報をvoid*にアドレスを格納し型の名前から
 * 　　　　  変換した識別用IDをキャスト時に使います
 *
 */
typedef struct {
    unsigned long long typeID; //!< 保持しているデータ型の名前から生成したID
    void* ptrUserData; //!< ユーザーデータをアドレスとして保持するアドレスの中身は知らない
}TypeData;

/**
 * @brief 渡された文字列をリトルエンディアンかビッグエンディアンに変換します。
 *
 * @param[in] mode //!< 0:リトルエンディアン / 1:ビッグエンディアン
 * @param src      //!< 変換元の文字列
 * @param srcSize  //!< 変換元の文字列の長さ
 * @return unsigned long long //!< 変換後の数値
 */
uint64_t convertEndian(
    unsigned char mode,
    const char* src,
    size_t srcSize
);

// void* SafeMalloc(unsigned long long _size, const char* _cptrFile, const int _line);
// void SafeFree(void **_wptr);

// /**
//  * @brief Xに格納されたものを文字列に置き換えます
//  *
//  */
// #define STRINGIFY(x) (#x)

/**
 * @brief typeに格納された型の名前からIDに変換する
 *
 */
#define TYPE_ID(type)\
    convertEndian(0,STRINGIFY(type),strlen(STRINGFY(type)))

// /**
//  * @brief ユーザー定義された変数をTypeDataにIDとアドレスで保持させる
//  * @param[in] userType ユーザー定義の型の名前に置き換える
//  * @param[in] userData ユーザー定義の変数の名前に置き換える
//  * @param[in] dataName TypeDataの変数名に置き換える
//  * @param[in] ...      ユーザー定義の型を初期化するための可変長引数
//  * @return dataName
//  */
// #define TYPE_DATA_INITIALIZE(userType,userData,dataName, ...)\
//     ((userData) = (userType){__VA_ARGS__});\
//     TypeData dataName = { 0, TYPE_ID(userType), (void*)(&userData) };

/**
 * @brief ユーザー定義されたデータ型を動的に確保
 * @param[in] userType ユーザー定義の型の名前に置き換える
 * @param[in] userData ユーザー定義の変数の名前に置き換える
 * @param[in] dataName TypeDataの変数名に置き換える
 *
 */
#define TYPE_DATA_CREATE(userType,userData)\
    (userType*) userData = SafeMalloc(sizeof(userType),__FILE__,__LINE__);

/**
 * @brief 安全に型の変換をするためのマクロ
 * 　　　　IDが合わない場合NULLポインタが返る
 *
 */
#define SAFE_CAST(type,typeID,typedData)\
((TYPE_ID(type) == (typeID) && typeData != NULL) ? \
    (type*)((typedData).ptrUserData) : NULL)

// /**
//  * @brief 安全にTypeDataからユーザーデータを取得する
//  *        1. マクロ引数がTypeDataであるかまたそのポインタのアドレスが有効か確認する
//  *        2. TypeDataのアドレスが有効でかつマクロ引数castTypeとtypeIDが一致するか確認する。
//  *        3. 上記の条件が一致する場合TypeDataのユーザーデータをcastTypeでキャストする。
//  *
//  * @param[in]     typeData    ユーザーデータをIDで管理保存している
//  * @param[in,out] castedData  TypeDataに預けているユーザーデータ
//  * @param[in]     castType    ユーザーデータの本来の型
//  */
// #define SAFE_POINTER_CAST(typeData,castedData,castType) \
//     if(typeData == NULL) { CUSTOM_ASSERT(!(typeData == NULL),("TypeDataのアドレスが不正です。")); }\
//     if(TYPE_ID(castType) != ((TypeData*)typeData)->typeID){ CUSTOM_ASSERT(!(TYPE_ID(castType) != ((TypeData*)typeData)->typeID), ("TypeDataが保持しているIDとTypeIDが一致しませんでした。")); }\
//     ((castType)castedData) = (castType)(((TypeData*)typeData)->ptrUserData);

#endif /* __CASTDEFINES_H__ */
