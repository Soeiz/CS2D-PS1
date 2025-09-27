// Number of VAG files to load
#define VAG_NBR 20
#define VAG_NBRG 1
#define VAG_NBRAK 1
#define MALLOC_MAX VAG_NBR + VAG_NBRG + VAG_NBRAK            // Max number of time we can call SpuMalloc
// convert Little endian to Big endian
#define SWAP_ENDIAN32(x) (((x)>>24) | (((x)>>8) & 0xFF00) | (((x)<<8) & 0x00FF0000) | ((x)<<24))
// Memory management table ; allow MALLOC_MAX calls to SpuMalloc() - libref47.pdf p.1044
char spu_malloc_rec[SPU_MALLOC_RECSIZ * (MALLOC_MAX + 1)]; 

// Custom struct to handle VAG files
typedef struct VAGsound {
    u_char * VAGfile;        // Pointer to VAG data address
    u_long spu_channel;      // SPU voice to playback to
    u_long spu_address;      // SPU address for memory freeing spu mem
    } VAGsound;
// VAG header struct (see fileformat47.pdf, p.209)

typedef struct VAGhdr {                // All the values in this header must be big endian
        char id[4];                    // VAGp         4 bytes -> 1 char * 4
        unsigned int version;          // 4 bytes
        unsigned int reserved;         // 4 bytes
        unsigned int dataSize;         // (in bytes) 4 bytes
        unsigned int samplingFrequency;// 4 bytes
        char  reserved2[12];           // 12 bytes -> 1 char * 12
        char  name[16];                // 16 bytes -> 1 char * 16
        // Waveform data after that
} VAGhdr;

// SPU settings
SpuCommonAttr commonAttributes;          // structure for changing common voice attributes
SpuVoiceAttr  voiceAttributes ;          // structure for changing individual voice attributes  

void initSnd(void){
    SpuInitMalloc(MALLOC_MAX, spu_malloc_rec);                      // Maximum number of blocks, mem. management table address.
    commonAttributes.mask = (SPU_COMMON_MVOLL | SPU_COMMON_MVOLR);  // Mask which attributes to set
    commonAttributes.mvol.left  = 0x3fff;                           // Master volume left
    commonAttributes.mvol.right = 0x3fff;                           // see libref47.pdf, p.1058
    SpuSetCommonAttr(&commonAttributes);                            // set attributes
    SpuSetIRQ(SPU_OFF);
    SpuSetKey(SpuOff, SPU_ALLCH);
}

u_long sendVAGtoSPU(unsigned int VAG_data_size, u_char *VAG_data){
    u_long transferred;
    SpuSetTransferMode(SpuTransByDMA);                              // DMA transfer; can do other processing during transfer
    transferred = SpuWrite (VAG_data + sizeof(VAGhdr), VAG_data_size);     // transfer VAG_data_size bytes from VAG_data  address to sound buffer
    SpuIsTransferCompleted (SPU_TRANSFER_WAIT);                     // Checks whether transfer is completed and waits for completion
    return transferred;
}

void setVoiceAttr(unsigned int pitch, long channel, unsigned long soundAddr ){
    voiceAttributes.mask=                                   //~ Attributes (bit string, 1 bit per attribute)
    (
      SPU_VOICE_VOLL |
      SPU_VOICE_VOLR |
      SPU_VOICE_PITCH |
      SPU_VOICE_WDSA |
      SPU_VOICE_ADSR_AMODE |
      SPU_VOICE_ADSR_SMODE |
      SPU_VOICE_ADSR_RMODE |
      SPU_VOICE_ADSR_AR |
      SPU_VOICE_ADSR_DR |
      SPU_VOICE_ADSR_SR |
      SPU_VOICE_ADSR_RR |
      SPU_VOICE_ADSR_SL
    );
    voiceAttributes.voice        = channel;                 //~ Voice (low 24 bits are a bit string, 1 bit per voice )
    voiceAttributes.volume.left  = 0x0;                  //~ Volume 
    voiceAttributes.volume.right = 0x0;                  //~ Volume
    voiceAttributes.pitch        = pitch;                   //~ Interval (set pitch)
    voiceAttributes.addr         = soundAddr;               //~ Waveform data start address
    voiceAttributes.a_mode       = SPU_VOICE_LINEARIncN;    //~ Attack rate mode  = Linear Increase - see libref47.pdf p.1091
    voiceAttributes.s_mode       = SPU_VOICE_LINEARIncN;    //~ Sustain rate mode = Linear Increase
    voiceAttributes.r_mode       = SPU_VOICE_LINEARDecN;    //~ Release rate mode = Linear Decrease
    voiceAttributes.ar           = 0x0;                     //~ Attack rate
    voiceAttributes.dr           = 0x0;                     //~ Decay rate
    voiceAttributes.rr           = 0x0;                     //~ Release rate
    voiceAttributes.sr           = 0x0;                     //~ Sustain rate
    voiceAttributes.sl           = 0xf;                     //~ Sustain level
    SpuSetVoiceAttr(&voiceAttributes);                      // set attributes
    SpuSetVoiceVolume(8, 0x2500, 0x2500); //Footstep
}

u_long setSPUtransfer(VAGsound * sound){
    // Return spu_address
    u_long transferred, spu_address;
    u_int pitch;
    const VAGhdr * VAGheader = (VAGhdr *) sound->VAGfile;
    pitch = (SWAP_ENDIAN32(VAGheader->samplingFrequency) << 12) / 44100L; 
    spu_address = SpuMalloc(SWAP_ENDIAN32(VAGheader->dataSize));                
    SpuSetTransferStartAddr(spu_address);                                       
    transferred = sendVAGtoSPU(SWAP_ENDIAN32(VAGheader->dataSize), sound->VAGfile);
    setVoiceAttr(pitch, sound->spu_channel, spu_address); 
    return spu_address;
}

void playSFX(VAGsound *  sound){
    // Set voice volume to max
    voiceAttributes.mask= ( SPU_VOICE_VOLL | SPU_VOICE_VOLR );
    voiceAttributes.voice        = sound->spu_channel;
    voiceAttributes.volume.left  = 0x1000;
    voiceAttributes.volume.right = 0x1000;
    SpuSetVoiceAttr(&voiceAttributes);
    // Play voice
    SpuSetKey(SpuOn, sound->spu_channel);
}   

// extern VAG files
extern u_char _binary_sounds_tick_vag_start;
extern u_char _binary_sounds_bombplant_vag_start;
extern u_char _binary_sounds_boom_vag_start;
extern u_char _binary_sounds_bboom_vag_start;
extern u_char _binary_sounds_terroristW_vag_start;
extern u_char _binary_sounds_defusing_vag_start;
extern u_char _binary_sounds_defusedV_vag_start;
extern u_char _binary_sounds_counterW_vag_start;
extern u_char _binary_sounds_footstep_vag_start;
extern u_char _binary_sounds_planted_vag_start;
extern u_char _binary_sounds_AK_vag_start;
extern u_char _binary_sounds_reloading1_vag_start;
extern u_char _binary_sounds_reloading2_vag_start;
extern u_char _binary_sounds_boop_vag_start;
extern u_char _binary_sounds_glock_vag_start;
extern u_char _binary_sounds_knife_vag_start;
extern u_char _binary_sounds_go_vag_start;
extern u_char _binary_sounds_alright_vag_start;
extern u_char _binary_sounds_letsgo_vag_start;
extern u_char _binary_sounds_lock_vag_start;

VAGsound soundBank[VAG_NBR] = {
      { &_binary_sounds_tick_vag_start,
        SPU_00CH, 0 },
      { &_binary_sounds_bombplant_vag_start,
        SPU_01CH, 0 },
      { &_binary_sounds_boom_vag_start,
        SPU_02CH, 0 },
      { &_binary_sounds_bboom_vag_start,
        SPU_03CH, 0 },
      { &_binary_sounds_terroristW_vag_start,
        SPU_04CH, 0 },
      { &_binary_sounds_defusing_vag_start,
        SPU_05CH, 0 },
      { &_binary_sounds_defusedV_vag_start,
        SPU_06CH, 0 },
      { &_binary_sounds_counterW_vag_start,
        SPU_07CH, 0 },
      { &_binary_sounds_footstep_vag_start,
        SPU_08CH, 0 },
      { &_binary_sounds_planted_vag_start,
        SPU_09CH, 0 },
      { &_binary_sounds_AK_vag_start,
        SPU_10CH, 0 },
      { &_binary_sounds_reloading1_vag_start,
        SPU_11CH, 0 },
      { &_binary_sounds_reloading2_vag_start,
        SPU_12CH, 0 },
      { &_binary_sounds_boop_vag_start,
        SPU_13CH, 0 },
      { &_binary_sounds_glock_vag_start,
        SPU_14CH, 0 },
      { &_binary_sounds_knife_vag_start,
        SPU_15CH, 0 },
      { &_binary_sounds_go_vag_start,
        SPU_16CH, 0 },
      { &_binary_sounds_alright_vag_start,
        SPU_17CH, 0 },
      { &_binary_sounds_letsgo_vag_start,
        SPU_18CH, 0 },
      { &_binary_sounds_lock_vag_start,
        SPU_19CH, 0 }
};

VAGsound soundBank2[VAG_NBR] = {
      { &_binary_sounds_boom_vag_start,
        SPU_00CH, 0 },
      { &_binary_sounds_bboom_vag_start,
        SPU_01CH, 0 },
      { &_binary_sounds_terroristW_vag_start,
        SPU_02CH, 0 },
      { &_binary_sounds_defusedV_vag_start,
        SPU_03CH, 0 },
      { &_binary_sounds_counterW_vag_start,
        SPU_04CH, 0 },
      { &_binary_sounds_planted_vag_start,
        SPU_05CH, 0 }
};