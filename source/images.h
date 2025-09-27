void LoadTexture(u_long * tim, TIM_IMAGE * tparam){     // This part is from Lameguy64's tutorial series : lameguy64.net/svn/pstutorials/chapter1/3-textures.html login/pw: annoyingmous
        OpenTIM(tim);                                   // Open the tim binary data, feed it the address of the data in memory
        ReadTIM(tparam);                                // This read the header of the TIM data and sets the corresponding members of the TIM_IMAGE structure
        LoadImage(tparam->prect, tparam->paddr);        // Transfer the data from memory to VRAM at position prect.x, prect.y
        DrawSync(0);                                    // Wait for the drawing to end
        if (tparam->mode & 0x8){ // check 4th bit       // If 4th bit == 1, TIM has a CLUT
            LoadImage(tparam->crect, tparam->caddr);    // Load it to VRAM at position crect.x, crect.y
            DrawSync(0);                                // Wait for drawing to end
    }
}

extern unsigned long _binary_tim_DEFAULT_DUST_tim_start[];
extern unsigned long _binary_tim_DEFAULT_DUST_tim_end[];
extern unsigned long _binary_tim_DEFAULT_DUST_tim_length;

extern unsigned long _binary_tim_DUSTTILE_tim_start[];
extern unsigned long _binary_tim_DUSTTILE_tim_end[];
extern unsigned long _binary_tim_DUSTTILE_tim_length;

extern unsigned long _binary_tim_TESTMAP_tim_start[];
extern unsigned long _binary_tim_TESTMAP_tim_end[];
extern unsigned long _binary_tim_TESTMAP_tim_length;

extern unsigned long _binary_tim_B_tim_start[];
extern unsigned long _binary_tim_B_tim_end[];
extern unsigned long _binary_tim_B_tim_length;

extern unsigned long _binary_tim_wall_tim_start[];
extern unsigned long _binary_tim_wall_tim_end[];
extern unsigned long _binary_tim_wall_tim_length;

extern unsigned long _binary_tim_bomb_tim_start[];
extern unsigned long _binary_tim_bomb_tim_end[];
extern unsigned long _binary_tim_bomb_tim_length;

TIM_IMAGE TESTMAP, DEFAULT_DUST, DUST, BLOGO, wwall, bomb;

//player ?
POLY_F4 *polyplayer = {0};                        

SVECTOR RotVectorplayer = {0, 0, 0};               
VECTOR  MovVectorplayer = {0, 0, CENTERX, 0};
VECTOR  ScaleVectorplayer = {ONE, ONE, ONE};       

SVECTOR VertPosplayer[4] = {     
        {-9, -9, 1 },                       
        {-9,  9, 1 },                       
        { 9, -9, 1 },                        
        { 9,  9, 1  }                                  
    };        

MATRIX PolyMatrixplayer = {0};  

SPRT * DEFAULT_DUSTT;       
DR_TPAGE * DUSTT;           

SPRT * TESTMAPP;            
DR_TPAGE * TESTMAPPING;     

SPRT * B;
DR_TPAGE * BB;

SPRT * DAWALL;
DR_TPAGE * DAWAALL;

SPRT * TEST;
DR_TPAGE * TESTTT;

SPRT * bombb;
DR_TPAGE * bbomb;

long polydepth;
long polyflag;
long OTz;


void loadImages(void) {
    LoadTexture(_binary_tim_DEFAULT_DUST_tim_start, &DEFAULT_DUST);
    LoadTexture(_binary_tim_TESTMAP_tim_start, &TESTMAP);
    LoadTexture(_binary_tim_DUSTTILE_tim_start, &DUST);  
    LoadTexture(_binary_tim_wall_tim_start, &wwall);  

    LoadTexture(_binary_tim_B_tim_start, &BLOGO);
    LoadTexture(_binary_tim_bomb_tim_start, &bomb);  
}

void doImages(void) {
    polyplayer = (POLY_F4 *)nextpri;                    
    // Set transform matrices for this polygon
    RotMatrix(&RotVectorplayer, &PolyMatrixplayer);     
    TransMatrix(&PolyMatrixplayer, &MovVectorplayer);
    ScaleMatrix(&PolyMatrixplayer, &ScaleVectorplayer); 
    SetRotMatrix(&PolyMatrixplayer);                    
    SetTransMatrix(&PolyMatrixplayer);                  
    setPolyF4(polyplayer);                              
    setRGB0(polyplayer, 0, 0, 0);                
    OTz = RotTransPers4(
                &VertPosplayer[0],      &VertPosplayer[1],      &VertPosplayer[2],      &VertPosplayer[3],
                (long*)&polyplayer->x0, (long*)&polyplayer->x1, (long*)&polyplayer->x2, (long*)&polyplayer->x3,
                &polydepth,
                &polyflag
                );                               
    //RotVector.vy += 4;
    //RotVector.vz += 4;                         
    addPrim(ot[db], polyplayer);                 
    nextpri += sizeof(POLY_F4);                  

   TEST = (SPRT *)nextpri; 
   setSprt(TEST);
   setRGB0(TEST, 128, 128, 128);        
   setXY0(TEST, -100 - curcoords[0] * 2, 0 + curcoords[1] * 2);
   setWH(TEST, 32, 32 );
   setClut(TEST, DUST.crect->x, DUST.crect->y);
   addPrim(ot[db], TEST);
   nextpri += sizeof(SPRT);
   TESTTT = (DR_TPAGE*)nextpri;
   setDrawTPage(TESTTT, 0, 1,getTPage(DUST.mode&0x3, 0,DUST.prect->x, DUST.prect->y )+32);
   addPrim(ot[db], TESTTT);                  
   nextpri += sizeof(DR_TPAGE);    

   B = (SPRT *)nextpri; //FUNNI THING, we can't place 2 sprites on the same layer without the older one getting "deleted" :(
   setSprt(B);
   setRGB0(B, 128, 128, 128);        
   setXY0(B, 160 - curcoords[0]  * 2, 20 + curcoords[1] * 2);
   setWH(B, 80, 80 );
   setClut(B, BLOGO.crect->x, BLOGO.crect->y);
   addPrim(ot[db], B);
   nextpri += sizeof(SPRT);
   BB = (DR_TPAGE*)nextpri;
   setDrawTPage(BB, 0, 1,getTPage(BLOGO.mode&0x3, 0,BLOGO.prect->x, BLOGO.prect->y));
   addPrim(ot[db], BB);                  
   nextpri += sizeof(DR_TPAGE);            
   

   DAWALL = (SPRT *)nextpri; 
   setSprt(DAWALL);
   setRGB0(DAWALL, 128, 128, 128);        
   setXY0(DAWALL, -225 - curcoords[0]  * 2, 100 + curcoords[1] * 2);
   setWH(DAWALL, 225, 150 );
   setClut(DAWALL, wwall.crect->x, wwall.crect->y);
   addPrim(ot[db], DAWALL);
   nextpri += sizeof(SPRT);
   DAWAALL = (DR_TPAGE*)nextpri;
   setDrawTPage(DAWAALL, 0, 1,getTPage(wwall.mode&0x3, 0,wwall.prect->x, wwall.prect->y));
   addPrim(ot[db], DAWAALL);                  
   nextpri += sizeof(DR_TPAGE);    

   TESTMAPP = (SPRT *)nextpri;
   setSprt(TESTMAPP);
   setRGB0(TESTMAPP, 128, 128, 128);        
   setXY0(TESTMAPP, -50 - curcoords[0] * 2, -50 + curcoords[1] * 2);
   setWH(TESTMAPP, 500, 500 );
   setClut(TESTMAPP, TESTMAP.crect->x, TESTMAP.crect->y);
   addPrim(ot[db], TESTMAPP);
   nextpri += sizeof(SPRT);
   TESTMAPPING = (DR_TPAGE*)nextpri;
   setDrawTPage(TESTMAPPING, 0, 1,getTPage(TESTMAP.mode&0x3, 0,TESTMAP.prect->x, TESTMAP.prect->y));
   addPrim(ot[db], TESTMAPPING);                  
   nextpri += sizeof(DR_TPAGE);       
}