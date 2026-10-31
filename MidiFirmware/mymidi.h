#ifndef __MYMIDI_H
#define __MYMIDI_H

#ifdef __cplusplus
extern "C" {
#endif

class myMidi : public USBMIDI {
  private:
    const int CRESCENDO_CHANNEL = 12-1;
    const int CRESCENDO_A = 74;
    const int CRESCENDO_D = CRESCENDO_A + 3;
    const char *ovrd_sysex_text [3]={"\x25   Metronome","\x3ESel CrGePeChGrSwBnk",NULL};
    char sysexBuf[80];
    char crescendoBank = ' ';
    unsigned int sysexIndex=0;
    unsigned long last_time=0;
  public:
    unsigned int getKeyboardChannel(void);
    unsigned int getButtonChannel(void);
    void setCrescendoBank(char bank ) { crescendoBank = bank; }
    virtual void handleNoteOff(unsigned int channel, unsigned int note, unsigned int velocity) ;
    virtual void handleNoteOn( unsigned int channel, unsigned int note, unsigned int velocity ) ;
    virtual void handleControlChange( unsigned int channel, unsigned int controller, unsigned int velocity ); 
//    int getChannelNoteIndex( unsigned int command, unsigned int channel, unsigned int note );
    virtual void handleSysExData(unsigned char ExData);
    virtual void handleSysExEnd(void);

};

extern myMidi midi;

#ifdef __cplusplus
}
#endif
#endif /* __MYMIDI_H */
