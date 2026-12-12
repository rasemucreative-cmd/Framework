/**
 * @file castDefines.c
 * @author rasemu
 * @brief リトルエンディアンまたはビッグエンディアンに変換する
 * @version 0.1
 * @date 2026-10-01
 * @par 変更履歴:
 *     - 2026-10-01: 新規作成
 *     - 2026-10-02: convertEndian関数の実装
 *
 * @copyright Copyright (c) 2026
 *
 */
#include <CastDefines.h>

uint64_t convertEndian(unsigned char mode, const char *src, size_t srcSize){
    uint64_t out = 0;
    size_t index = 0;

    if(srcSize == 0 || src == NULL) return 0;

    if(srcSize > sizeof(uint64_t)){
        return 0;
    }


    if(mode == 0){
        for(index = 0; index <= srcSize - 1; ++index){
            out |= ((uint64_t)(unsigned char)src[index] << (index * 8));
        }
    }else if(mode == 1){
        for(index = 0; index < srcSize; ++index){
            out |= ((uint64_t)(unsigned char)src[srcSize - 1 - index] << (index * 8));
        }
    }else{
        return 0;
    }
    return out;
}
