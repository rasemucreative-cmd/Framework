#include <conio.h>
#include <stdio.h>
#include <GameScene.h>

/* Initialize */
int GameScene_Initialize(void){
    puts("GameScene_Initialize");
    return 0;
}

/* Update */
int GameScene_Update(
    const SceneContext* _cptrContext,
    double _deltaTime,
    double _elapsedTime
){
    _deltaTime ;
    _elapsedTime ;
    puts("GameScene_Update");

    if(_cptrContext == NULL){ return 1; }

    if(_kbhit()){
        char key = _getch();
        if(key == 'c'){
            int result = _cptrContext->RequestChange("TitleScene");
            if(result != 0) {
                return 2;
            }
        }
    }

    return 0;
}

/* Exit */
int GameScene_Exit(void){
    puts("GameScene_Exit");
    return 0;
}