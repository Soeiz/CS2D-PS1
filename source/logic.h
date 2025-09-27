TILE * PADL;                    // Tile primitives
TILE * TRIGGERL;
TILE * PADR;
TILE * TRIGGERR;
TILE * START, * SELECT;

int pad, oldpad;

void loadSounds(int WsoundBank) {

	SpuSetKey(SPU_ALL,SPU_OFF);

    SpuFree(1000);

    u_long spu_address;

    // Init Spu
    SpuInit();
    // Init sound settings
    initSnd();

    switch(WsoundBank) {
	    default:
	    case 1:
		    for (u_short vag = 0; vag < VAG_NBR; vag++ ){
		        soundBank[vag].spu_address = setSPUtransfer(&soundBank[vag]);
		    }
    	break;
    	case 2:
		    for (u_short vag = 0; vag < VAG_NBR; vag++ ){
		        soundBank2[vag].spu_address = setSPUtransfer(&soundBank2[vag]);
		    }
    	break;

    }

}

void sayVoiceLine(void) {
    voicelineframe++;

	switch(VoiceLine) {
		case 1: // T Win Via bomb OR Kills
		case 2:
            if (SpuGetKeyStatus(SPU_00CH) == SPU_ON) { //situ 1 
                SpuSetKey(SPU_00CH, SPU_OFF);
                playSFX(&soundBank[2]);
            }
            if (voicelineframe == 5 && VoiceLine == 1) {
                playSFX(&soundBank[3]);
            }
            if (voicelineframe == 25) {
                playSFX(&soundBank[13]);
            }
            if (voicelineframe == 30) {
                playSFX(&soundBank[4]);
	            VoiceLine = 0;
	            voicelineframe = 0;
            }

		break;
		case 3:// CT Win Via Defuse

			switch(voicelineframe) {
				case 4:
                	playSFX(&soundBank[13]);

				break;
				case 10:
                	playSFX(&soundBank[6]);

				break;
				case 115:
                	playSFX(&soundBank[13]);

				break;
				case 144:
                	playSFX(&soundBank[13]);

				break;
				case 150:
                	playSFX(&soundBank[7]);

				break;
				case 180:
                	playSFX(&soundBank[4]);

				break;
				case 270:
                	playSFX(&soundBank[13]);
		            VoiceLine = 0;
		            voicelineframe = 0;
				break;
			}

		break;

		case 4: // CT Win Via Kills OR Time
		case 5:
            if (voicelineframe == 4) {
                playSFX(&soundBank[13]);
            }
            if (voicelineframe == 10) {
                playSFX(&soundBank[7]);
            }
            if (voicelineframe == 40) {
                playSFX(&soundBank[4]);
            }
            if (voicelineframe == 130) {
                playSFX(&soundBank[13]);
	            VoiceLine = 0;
	            voicelineframe = 0;
            }

		break;

		case 6: //Bomb has been planted
        	if (voicelineframe == 1) {
	            playSFX(&soundBank[13]);
	        }
	        if (voicelineframe == 7) {
	            playSFX(&soundBank[1]);
	        }
	        if (voicelineframe == 100) {
	            playSFX(&soundBank[13]);
	            VoiceLine = 0;
	            voicelineframe = 0;
	        }

		break;
	}
}

void collisionfunc(int X, int Y, int W, int H) {
	if (Y <= curcoords[1] -1 && curcoords[1] -1 <= Y + H && X <= curcoords[0] -1 && curcoords[0] -1 <= X + W) {collision = true;} else {collision = false;}
}

int checkStillColiding(int X, int Y, int W, int H, bool XorY, bool negative) {
	if (!XorY) { //Y
		if (negative) {
			return block1[1] <= curcoords[1] -2 && curcoords[1] -2 <= block1[1] + block1[3];

		} else {
			return block1[1] <= curcoords[1] +2 && curcoords[1] +2 <= block1[1] + block1[3];

		}

	} else { //X

		if (negative) {
			return block1[0] <= curcoords[0] -2 && curcoords[0] -2 <= block1[0] + block1[2];

		} else {
			return block1[0] <= curcoords[0] +2 && curcoords[0] +2 <= block1[0] + block1[2];

		}
	}
}

void CheckIfinsite(void) {
	if (curcoords[0] > site[0] && curcoords[0] < site[0] + site[2] && curcoords[1] > site[1] && curcoords[1] < site[1] + site[3]) {insite = true;} else {insite = false;}
}
 
void directionfunc(void) {

	//collision = false; //Why here ? Because if there's multiple collisions, they will cancel each others if we set things like if () {true} else {false}. So one false set here.

    down = pad & PADLdown;
    up = pad & PADLup;
    left = pad & PADLleft;
    right = pad & PADLright;

    //Now doing the real direction

    /* 	
   		down = 3
     	up = 6
     	right = 4
     	left = 5

     	3+5 = 8
     	3+4 = 7

     	6+4 = 10
     	6+5 = 11
	*/

    direction = (down*3) + (right*4) + (left*5) + (up*6);

    switch(direction) {
    	case 3 :
    		if (collision) { if (!(checkStillColiding(block1[0],block1[1],block1[2],block1[3],false,false))) {return;}}
    		curcoords[1]--; //Down
    	break;
    	case 6 :
    		if (collision) { if (!(checkStillColiding(block1[0],block1[1],block1[2],block1[3],false,true))) {return;}}
    		curcoords[1]++; //Up
    	break;
    	case 4 :
    		if (collision) {if (!(checkStillColiding(block1[0],block1[1],block1[2],block1[3],true,true))) {return;}}
    		curcoords[0]++; //Right
    	break;
    	case 5 :
    		if (collision) {if (!(checkStillColiding(block1[0],block1[1],block1[2],block1[3],true,false))) {return;}}
    		curcoords[0]--; //Left
    	break;
    	case 8 : //Down and left
    		if (collision) {return;}

    		curcoords[1]--; //Down
    		curcoords[0]--; //Left
    	break;
    	case 7 : //Down and right
    		if (collision) {return;}

    		curcoords[1]--; //Down
    		curcoords[0]++; //Right
    	break;
    	case 10 : //Up and left
    		if (collision) {return;}

    		curcoords[1]++; //Up
    		curcoords[0]++; //Right
    	break;
    	case 11 : //Up and right
    		if (collision) {return;}

    		curcoords[1]++; //Up
    		curcoords[0]--; //Left
    	break;
    }



    /*for (int i=1;i<numberblock;i++) { //TODO
    	char blocker[7];
    	sprintf(blocker, "block%d",i);

    	char *var = blocker;

    	collisionfunc(var[0],var[1],var[2],var[3]);
    }*/

    collisionfunc(block1[0],block1[1],block1[2],block1[3]);

    CheckIfinsite();
}

void createbullet(void) {

}

void shoot(void) {
	randomSeeder++;

	if (plantingframes == 0) {
		switch(curweapon) {
			case 2:
	            playSFX(&soundBank[10]);
	            SpuSetVoiceVolume(10, 0x2200, 0x2200);
	            createbullet();
	            bulletsprimary--;
			break;
			case 1:
				int e = 1;

				if (subW == 2 && burstmode == true) {e = 3;}

	            for (int i = 0; i < e; i++) {
	                if (bulletssub > 0) {
	                    playSFX(&soundBank[14]);
	                    SpuSetVoiceVolume(14, 0x0800, 0x0800);
	                    createbullet();
	                    bulletssub--;
	                }
	            } 
			break;
			case 0:
            	playSFX(&soundBank[15]);
			break;
		}
	}
}

void reloadSystem(void) {
	//If there's at least one bullet missing from the gun
    if (reloadframes == 0 && bulletsprimary != priammo || reloadframes == 0 && bulletssub != subammo) {
        reloadframes = reloadsample;
        weaponreloading = curweapon;
    }

    reloadframes--;

    if (reloadframes == reloadsample - 1) { //Right after pressing button
        playSFX(&soundBank[11]);
        SpuSetVoiceVolume(11, 0x2200, 0x2200);
    }

    switch(reloadframes) {
    	case 10 :
	        playSFX(&soundBank[12]);
	        SpuSetVoiceVolume(12, 0x2200, 0x2200);
    	break;
    	case 1 :
	        if (weaponreloading == 1) {bulletssub = subammo;}
	        if (weaponreloading == 2) {bulletsprimary = priammo;}
	        reloadframes--;
	        reloading = false;
    	break;
    }

    if (weaponreloading != curweapon) { //PUNISH HIM if he switches the gun
        reloadframes = 0; //no ammo for u
        reloading = false;
        if (SpuGetKeyStatus(SPU_12CH) == SPU_ON) {SpuSetKey(SPU_12CH, SPU_OFF);}
        if (SpuGetKeyStatus(SPU_11CH) == SPU_ON) {SpuSetKey(SPU_11CH, SPU_OFF);}
    }
}

void changeWeapons(bool pickupC4) {
	if (pickupC4) {
        if (bombplanted == false && curweapon != 3) {
            curweapon = 3; //C4
            weight = 1;
        } else {
            curweapon = 0; //Knife
            weight = 1;
        }

		return;
	}

	switch(curweapon) {
    	default: // Knife or C4 to Main
		case 1: //Pistol to Main
            curweapon = 2;

            switch(mainWeapon) {
            	case 1: //M3
		            basedamage = 26;
		            priammo = 8;
		            weight = 2;
		            cooldownsample = 60;
		            reloadsample = 25;
            	break;

            	case 2: //XM1014
		            basedamage = 14;
		            priammo = 7;
		            weight = 2;
		            cooldownsample = 15;
		            reloadsample = 25;
            	break;

            	case 3: //Mac 10 / TMP
            		if (team == 0) {
			            basedamage = 9;
			            priammo = 30;
			            weight = 1;
			            cooldownsample = 5;
			            reloadsample = 90;
			        } else {
			            basedamage = 9;
			            priammo = 30;
			            weight = 1;
			            cooldownsample = 5;
			            reloadsample = 60;
			        }
            	break;

            	case 4: //MP 5
		            basedamage = 13;
		            priammo = 30;
		            weight = 2;
		            cooldownsample = 8;
		            reloadsample = 90;
            	break;

            	case 5: //P90
	                basedamage = 11;
	                priammo = 50;
	                weight = 2;
	                cooldownsample = 5;
	                reloadsample = 90;
            	break;

            	case 6: //UMP45
	                basedamage = 15;
	                priammo = 25;
	                weight = 2;
	                cooldownsample = 9;
	                reloadsample = 90;
            	break;

            	case 7: //Galil / FAMAS
            		if (team == 0) {
		                basedamage = 13;
		                priammo = 35;
		                weight = 2;
		                cooldownsample = 8;
		                reloadsample = 60;
            		} else {
		                basedamage = 14;
		                priammo = 25;
		                weight = 2;
		                cooldownsample = 8;
		                reloadsample = 60;
            		}
            	break;

            	case 8: //AK / M4A1
            		if (team == 0) {
		                basedamage = 22;
		                priammo = 30;
		                weight = 2;
		                cooldownsample = 8;
		                reloadsample = 90;
		            } else {
		                basedamage = 22;
		                priammo = 30;
		                weight = 2;
		                cooldownsample = 8;
		                reloadsample = 60;
		            }
            	break;

            	case 9: //SG / AUG
            		if (team == 0) {
		                basedamage = 24;
		                priammo = 30;
		                weight = 2; //Zoom
		                cooldownsample = 9;
		                reloadsample = 90;
            		} else {
		                basedamage = 24;
		                priammo = 30;
		                weight = 2; //Zoom
		                cooldownsample = 9;
		                reloadsample = 120;
            		}
            	break;

            	case 10: //SCOUT
	                basedamage = 45;
	                priammo = 10;
	                weight = 1; //Zoom
	                cooldownsample = 60;
	                reloadsample = 60;
            	break;

            	case 11: //AWP
	                basedamage = 50;
	                priammo = 10;
	                weight = 3; //Zoom
	                cooldownsample = 126;
	                reloadsample = 120;
            	break;

            	case 12: //G3
	                basedamage = 32;
	                priammo = 20;
	                weight = 3; //Zoom
	                cooldownsample = 14;
	                reloadsample = 120;
            	break;

            	case 13: //SG
	                basedamage = 30;
	                priammo = 30;
	                weight = 3; //Zoom
	                cooldownsample = 14;
	                reloadsample = 120;
            	break;

            	case 14: //M249
	                basedamage = 15;
	                priammo = 100;
	                weight = 3;
	                cooldownsample = 5;
	                reloadsample = 120;
            	break;
            }
        break;
    	case 2: //Main to pistol
    		curweapon = 1;

    		switch(subW) {
    			case 1:
	                basedamage = 24;
	                subammo = 12;
	                weight = 1;
	                cooldownsample = 20;
	                reloadsample = 60;
    			break;
    			case 2:
	                basedamage = 21;
	                subammo = 20;
	                weight = 1;
	                cooldownsample = 20;
	                reloadsample = 60;
    			break;
    			case 3:
	                basedamage = 34;
	                subammo = 7;
	                weight = 1;
	                cooldownsample = 30;
	                reloadsample = 60;
    			break;
    			case 4:
	                basedamage = 22;
	                subammo = 13;
	                weight = 1;
	                cooldownsample = 20;
	                reloadsample = 90;
    			break;
    			case 5:
	                basedamage = 22;
	                subammo = 15;
	                weight = 1;
	                cooldownsample = 15;
	                reloadsample = 90;
    			break;
    			case 6:
	                basedamage = 18;
	                subammo = 20;
	                weight = 1;
	                cooldownsample = 10;
	                reloadsample = 120;
    			break;
    		}
    	break;
	}
}

void actions(void) {
	if (pad & PADRup) {
		if (!limiterWeapon) {changeWeapons(false); limiterWeapon = true;}
	}

    if (pad & PADL1) { //pick C4 or knife
		if (!limiterWeapon) {changeWeapons(true); limiterWeapon = true;}
    }

    if (!(pad & PADL1) && !(pad & PADRup)) {limiterWeapon = false;}

    if (pad & PADRright && !reloading) {
    	switch(curweapon) {
    		case 1:
    			if (bulletssub != subammo) {
    				reloading = true;
    			}
    		break;
    		case 2:
    			if (bulletsprimary != priammo) {
    				reloading = true;
    			}
    		break;
    	}
    }

    switch(curweapon) {
    	case 3: 
    		//C4
    		if (team == 0 && insite && direction == 0 && pad & PADR2) {
	            plantingframes++;
	            Ran(25);
	            if (RAN == 1 && plantingbeeps > 0) {
	                playSFX(&soundBank[0]);
	                plantingbeeps--;
	            }
	            if (plantingframes == 240) {
	                bombplanted = true;
	                plantingframes = 0;
	                plantingbeeps = 4;
	                curweapon = 0;
	                
	                VoiceLine = 6;
	                playSFX(&soundBank[9]);
	                minutes = 0;
	                seconds = timerbomb / 60;
	                timer = 0;

	            }
    		} else {plantingframes = 0; plantingbeeps = 4;}

    	break;

    	case 2:
            //Main weapon
            //AK
            if (cooldownweapon == 0 && reloading == false && pad & PADR2) {
                if (bulletsprimary > 0) {
                    if (defusing == false) {
                        shoot();
                        cooldownweapon = cooldownsample;
                    }
                } else {
                    reloading = true;
                    weaponreloading = 2;
                }
            }
    	break;

    	case 1:
            //Sub weapon
            //Glock
            if (cooldownweapon == 0 && reloading == false && pad & PADR2) {
                if (bulletssub > 0) {
                    if (defusing == false) {
                        shoot();
                        cooldownweapon = cooldownsample;
                    }
                } else {
                    reloading = true;
                    weaponreloading = 1;
                }
            }
    	break;

    	case 0:
    		//Knife
            if (cooldownweapon == 0 && pad & PADR2) {
                if (defusing == false) {
                    shoot(); //slash
                    cooldownweapon = 20;
                }
            }

    	break;
    }



    if (pad & PADL2) { //Special things from weapons

        if (!limiterBurstMode) {
            if (curweapon == 1) {//Switch to burst mode 
                if (subW == 2) {
                    burstmode = !burstmode;
                    limiterBurstMode = true;
                }
            }  
        }

        if (curweapon == 0) { //Knife big attack
            if (cooldownweapon == 0) {
                if (defusing == false) {
                    shoot(); //slash
                    cooldownweapon = 70;
                }
            }
        }
    }
    if (!(pad & PADL2)) {limiterBurstMode = false;}


    if (pad & PADstart && team == 0 && insite && bombplanted) {
        defusingtick++;
        if (defusingtick == 1) {
        	defusing = true;
            playSFX(&soundBank[5]);
            SpuSetVoiceVolume(5, 0x2200, 0x2200);
        }
        if (hasdefusingkit && defusingtick == 360 || defusingtick == 720) {defused = true; VoiceLine = 3; GameEnded = true;}
    } else {defusingtick = 0; defusing = false;}

}

void initWeapons(void) {
    changeWeapons(false); 
    changeWeapons(false);

    if (initW == true) {
        bulletsprimary = priammo;
        bulletssub = subammo;
        initW = false;
    }
    Ran(5); // Ran of 5 NOT Ran of 4!

    switch(RAN) {
    	default:
    	case 1:
    		playSFX(&soundBank[16]);

    	break;
    	case 2:
    		playSFX(&soundBank[17]);

    	break;
    	case 3:
    		playSFX(&soundBank[18]);

    	break;
    	case 4:
    		playSFX(&soundBank[19]);

    	break;
    	//No five since WE NEED TO ADD ONE TO THE RAN FUNC
    }
}

void printsystem(void) {
	FntPrint("Hello CS !  %d %d %d pos %d %d\n", RAN, timerbomb, curweapon, curcoords[0], curcoords[1]);        
	if (seconds < 10) {
        FntPrint("Time left %d:0%d\n", minutes, seconds);
    } else {
        FntPrint("Time left %d:%d\n", minutes, seconds);
    }
    FntPrint("Ammo Primary %d, sub %d\n", bulletsprimary, bulletssub);
   	FntPrint("Health %d, Protection %d\n", health, protection);
}

void clocktimer(void) {
    timer++;
    if (timer == 60) {
        timer = 0;
        seconds--;
        srand(randomSeeder + minutes * 55 + seconds);
    }
    if (seconds == -1) { //If no more time
    	if (minutes == 0 && !bombplanted) {
    		GameEnded = true;
    		seconds = 0;
    		VoiceLine = 5;

    	} else {
	        seconds = 59;
	        minutes--;
    	}

    }
    /*if (minutes == -1) {
        gameendingvar = 5; 
        minutes = 0;
        seconds = 0;
    }*/

    if (cooldownweapon > 0) {cooldownweapon--;}
}

void bombtimer(void) {
    //if ( bombdelay = 0.1 + 0.9 * ((seconds/45*100) * 0.15) > 0) {playSFX(&soundBank[0]);} //Doesn't work maybe because the PS can't handle this type of shit

	timerbomb--;

    switch(timerbomb) { //Ticking sound get faster after said time

    	case 1050:
    		beepolddelay = 55;
    	break;
    	case 840:
    		beepolddelay = 40;
    	break;
    	case 630:
    		beepolddelay = 30;
    	break;
    	case 402:
    		beepolddelay = 15;
    	break;
    	case 168:
    		beepolddelay = 5;
    	break;

    }

    if (timerbomb%2 == 0 || timerbomb%3 == 0 || timerbomb%7 == 0 || timerbomb%19 == 0) {
        beepddelay--;
    }

    if (beepddelay < 1) {
        playSFX(&soundBank[0]);


        beepddelay = beepolddelay;
        //beepolddelay = beepolddelay - 1;
    }      

    if (timerbomb < 2) {
    	VoiceLine = 1;
    	GameEnded = true;
    	//loadSounds(2);

    }
}

void RespawnGame(void) {

	//loadSounds(1);

	TickBeforeRespawn = 0; 
	GameEnded = false;

	minutes = 2;
	seconds = 0;

	bombplanted = false;
	initW = true;

	beepddelay = 70;
	beepolddelay = 70;
	timerbomb = 2100;

	if (team == 0) { 

		Ran(abs(TSpawn[0]) + abs(TSpawn[1]));
		curcoords[0] = TSpawn[0] + RAN;

		Ran(abs(TSpawn[2]) + abs(TSpawn[3]));
		curcoords[1] = TSpawn[2] + RAN;
	} else {
		Ran(abs(CTSpawn[0]) + abs(CTSpawn[1]));
		curcoords[0] = CTSpawn[0] + RAN;

		Ran(abs(CTSpawn[2]) + abs(CTSpawn[3]));
		curcoords[1] = CTSpawn[2] + RAN;

	}
}
