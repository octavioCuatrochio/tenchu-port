/* libsnd (Sony sound library) subset used by Tenchu, for the PC port. */
#pragma once
short SsVabOpenHead(unsigned char* addr, short vabid);
short SsVabTransBody(unsigned char* addr, short vabid);
short SsVabTransCompleted(short immediateFlag);
void  SsVabClose(short vabid);
void  SsInit(void);
void  SsQuit(void);
void  SsStart(void);
void  SsEnd(void);
void  SsSetTickMode(int tick_mode);
void  SsSetMVol(short voll, short volr);
void  SsSetSerialAttr(char s_num, char attr, char mode);
void  SsSetSerialVol(char s_num, short voll, short volr);
void  SsSetMono(void);
void  SsSetStereo(void);
short SsUtKeyOnV(short voice, short vabId, short prog, short tone, short note, short fine, short voll, short volr);
short SsUtKeyOn(short vabId, short prog, short tone, short note, short fine, short voll, short volr);
short SsUtKeyOff(short voice, short vabId, short prog, short tone, short note);
short SsUtKeyOffV(short voice);
void  SsUtAllKeyOff(short mode);
short SsUtSetVVol(short vc, short voll, short volr);
short SsUtGetVVol(short vc, short* voll, short* volr);
short SsUtChangePitch(short voice, short vabId, short prog, short old_note, short old_fine, short new_note, short new_fine);
short SsUtChangePan(short vc, short pan);
short SsUtAutoPan(short vc, short start_pan, short end_pan, short delta_time);
void  SsSetReservedVoice(char voices);

/* dev-kit PC file server (PsyQ libsn): not present on a retail console, every call fails */
int PCinit(void);
int PCopen(char* name, int flags, int perms);
int PCcreat(char* name, int perms);
int PClseek(int fd, int offset, int mode);
int PCread(int fd, char* buff, int len);
int PCwrite(int fd, char* buff, int len);
int PCclose(int fd);
