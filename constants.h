#include <sys/types.h>
#include <stdio.h>
#include <stdbool.h>
#include <libgte.h>
#include <libetc.h>
#include <libgpu.h>
#include <libsnd.h>
#include <libspu.h>
#include <libapi.h>

#include <rand.h>
#include <abs.h>

#define VMODE 0                 // Video Mode : 0 : NTSC, 1: PAL
#define SCREENXRES 320          // Screen width
#define SCREENYRES 240          // Screen height
#define CENTERX SCREENXRES/2    // Center of screen on x 
#define CENTERY SCREENYRES/2    // Center of screen on y
#define MARGINX 0                // margins for text display
#define MARGINY 32
#define FONTSIZE 8 * 7           // Text Field Height
#define OTLEN 8              // Ordering Table Length 
DISPENV disp[2];                 // Double buffered DISPENV and DRAWENV
DRAWENV draw[2];
short db = 0;                      // index of which buffer is used, values 0, 1

u_long ot[2][OTLEN];     // double ordering table of length 8 * 32 = 256 bits / 32 bytes
char primbuff[2][32768];     // double primitive buffer of length 32768 * 8 =  262.144 bits / 32,768 Kbytes
char *nextpri = primbuff[0]; // pointer to the next primitive in primbuff. Initially, points to the first bit of primbuff[0]

void init(void) {
    ResetGraph(0);                 // Initialize drawing engine with a complete reset (0)
    InitGeom();
    SetGeomOffset(CENTERX,CENTERY);
    SetGeomScreen(CENTERX);
    SetDefDispEnv(&disp[0], 0, 0         , SCREENXRES, SCREENYRES);     // Set display area for both &disp[0] and &disp[1]
    SetDefDispEnv(&disp[1], 0, SCREENYRES, SCREENXRES, SCREENYRES);     // &disp[0] is on top  of &disp[1]
    SetDefDrawEnv(&draw[0], 0, SCREENYRES, SCREENXRES, SCREENYRES);     // Set draw for both &draw[0] and &draw[1]
    SetDefDrawEnv(&draw[1], 0, 0         , SCREENXRES, SCREENYRES);     // &draw[0] is below &draw[1]
    if (VMODE)                  // PAL
    {
        SetVideoMode(MODE_PAL);
        disp[0].disp.y = disp[1].disp.y = 8;
        }
    SetDispMask(1);                 // Display on screen    
    setRGB0(&draw[0], 50, 50, 50); // set color for first draw area
    setRGB0(&draw[1], 50, 50, 50); // set color for second draw area
    draw[0].isbg = 1;               // set mask for draw areas. 1 means repainting the area with the RGB color each frame 
    draw[1].isbg = 1;
    PutDispEnv(&disp[db]);          // set the disp and draw environnments
    PutDrawEnv(&draw[db]);
    FntLoad(960, 0);                // Load font to vram at 960,0(+128)
    FntOpen(MARGINX, SCREENYRES - MARGINY - FONTSIZE, SCREENXRES - MARGINX * 2, FONTSIZE, 0, 280 ); // FntOpen(x, y, width, height,  black_bg, max. nbr. chars
}

void display(void) {
    DrawSync(0);                    // Wait for all drawing to terminate
    VSync(0);                       // Wait for the next vertical blank
    PutDispEnv(&disp[db]);          // set alternate disp and draw environnments
    PutDrawEnv(&draw[db]);  
    DrawOTag(&ot[db][OTLEN - 1]);
    db = !db;                       // flip db value (0 or 1)
    nextpri = primbuff[db];
}

bool up,down,left,right;

int curY, curX, direction, weight;

int curcoords[4] = {0,0,5,5};//X,Y,HEIGHT,WIDTH

bool bombplanted;

bool initW = true;

int curweapon = 1; //0 knife, 1 pistol, 2 main, 3 C4 (4 grenade, 5 grenade, 6 grenade,)

int team = 0; // 0 T, 1 CT

int basedamage, priammo, bulletsprimary, subammo, bulletssub, cooldownsample, cooldownweapon, reloadsample, reloadframes, weaponreloading = 0;
bool reloading = false;
int plantingframes = 0;
int plantingbeeps = 4;

bool limiterWeapon = false;
bool limiterBurstMode = false;


//Weapon selection
int subW = 2; //1 is USP, 2 Glock, 3 Deagle, 4 P228, 5 Elite, 6 Five-seven
bool burstmode = false;

int mainWeapon = 14; 
/*
    if CT:
        1 is M3, 2 is XM1014;
        3 TMP, 4 MP5, 5 P90, 6 UMP45;
        7 FAMAS, 8 M4A11, 9 AUG, 10 Scout, 11 AWP, 12 G3, 13 SG
        14 is M249
    if T:
        1 is M3, 2 is XM1014;
        3 Mac 10, 4 MP5, 5 P90, 6 UMP45;
        7 Galil, 8 AK, 9 SG, 10 Scout, 11 AWP, 12 G3, 13 SG;
        14 is M249
*/

int randomSeeder = 0; //Add 1 for every frame you shoot and during time. Used for random


bool bombcarrier = true;

bool defusing = false;
int defusingtick = 0;
bool hasdefusingkit = false;
bool defused = false;

bool insite = false;

int site[4] = {0,10,40,40};

int bombdelay = 60;
int timerbomb = 2100;

int beepddelay = 70;
int beepolddelay = 70;

int timer;
int minutes = 2;
int seconds = 0;

int health = 100;
int protection;

int VoiceLine = 0;
int voicelineframe = 0;

bool GameEnded = false;
int TickBeforeRespawn = 0;

int RAN;
int Ran(int max)
{
    RAN = (rand()%max);
    if (RAN == 0) {RAN++;}
    return 0;
} 

int TSpawn[4] = {-100,0,-100,0};
int CTSpawn[4] = {300,400,300,400};

/*
typedef struct blocks {
    int block1[4]; //X,Y,WIDTH,HEIGHT
    int block2[4]; //X,Y,WIDTH,HEIGHT
    } blocks;   
*/
int block1[4] = {-190,-70,112,80}; //X,Y,WIDTH,HEIGHT

int block2[4] = {-126,48,16,16}; //X,Y,WIDTH,HEIGHT

int testmap[6][10] = {
    1,1,1,0,0,0,0,0,0,0,
    1,0,0,0,0,0,0,0,0,0,
    1,0,0,0,0,0,0,0,0,0,
    1,0,0,0,0,0,0,0,0,0,
    1,0,0,0,0,0,0,0,0,0,
    1,1,1,0,0,0,0,0,0,0
};

int numberblock = 2;

bool collision = false;