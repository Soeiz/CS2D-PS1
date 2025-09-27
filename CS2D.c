#include "constants.h"
#include "source/images.h"
#include "source/sounds.h"
#include "source/logic.h"

int main(void) {

    u_long spu_address;

    // Init Spu
    SpuInit();
    // Init sound settings
    initSnd();

    // Beware that the SPU only has 512KB of RAM so a 'soundbank' should stay within that limit.
    // If more is needed, a second soundbank could be loaded on demand.
    init();                         // execute init()

    PadInit(0);  

    loadImages();

    //loadSounds(2);
    //loadSounds(1);

    // Init Spu
    SpuInit();
    // Init sound settings
    initSnd();

    for (u_short vag = 0; vag < VAG_NBR; vag++ ){
        soundBank[vag].spu_address = setSPUtransfer(&soundBank[vag]);
    }

    //LoadSounds doesn't work

    while (1){   
        randomSeeder++;

        if (initW) {initWeapons();} //Mainly to load the sub and primary weapon AND voices

        pad = PadRead(0);
        ClearOTagR(ot[db], OTLEN);

        //if (!GameEnded) {
            if (reloading) {reloadSystem();}
            directionfunc();
            actions();
        //} //So that we can change the VAGs without having weird sounds glitches.

        if (VoiceLine != 0) {sayVoiceLine();}

        doImages();


        if (!(seconds == -1 && minutes == 0) && !GameEnded) { clocktimer(); }

        if (GameEnded) {
            TickBeforeRespawn++; 
            if (TickBeforeRespawn == 1) {}
            if (TickBeforeRespawn > 270) {RespawnGame();}
        }

        if (bombplanted && timerbomb > 0 && !defused) {bombtimer();}

        printsystem();

        FntFlush(-1);               // Draw printe stream
        display();                  // Execute display()

    }
    return 0;
}
