/* libsnd subset for the PC port, on PsyCross's libspu (OpenAL).
 *
 * VAB banks: SsVabOpenHead keeps the header (VabHdr, 128 ProgAtr, a 16-VagAtr block for each program that
 * has tones, the VAG size table), SsVabTransBody puts the VAG data into SPU RAM (SpuSetTransferStartAddr +
 * SpuWrite), the SsUt* calls play its tones on the 24 SPU voices (SpuSetVoiceAttr + SpuSetKey).
 * No sequences (SEQ/SEP): Tenchu plays its music as XA from the CD.
 *
 * Volumes: libsnd's are 0..127, the SPU's 0..0x3FFF. A voice gets
 *   key-on volume * tone vol * program mvol * bank mvol / 127^3,
 * panned with tone pan + program mpan + bank pan (64 = centre each); the master volume (SsSetMVol) is the
 * SPU's main volume, which also scales the CD.
 * Pitch: the tone's centre note (+ its fine shift, 1/128 semitone) plays at 0x1000 (44.1 kHz).
 *
 * NOTE: PsyCross plays no ADSR envelope (the tones' adsr1/adsr2 are handed over all the same): a key-off
 * stops the voice at once. Tenchu's tones all use attack 0, sustain level max, sustain rate off
 * (adsr1 0x80FF, adsr2 0xDFFF), so only the slow release after a key-off is missing. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "libsnd.h"
#include <psx/libspu.h>

void port_unimplemented(const char* name, unsigned psx_addr);
extern int PsyX_SPUAL_InitSound(void);	/* PsyCross: opens OpenAL (once); without a device the SPU calls do nothing */

#define SS_VAB_MAX		16
#define SS_VOICE_MAX	24
#define SS_PROG_MAX		128
#define SS_TONE_MAX		16
#define SPU_RAM_START	0x1010		/* below: the SPU's CD/voice 1+3 buffers and the "silent" block */
#define SPU_RAM_END		0x80000		/* 512 KB */

/* ---- VAB layout ---- */

typedef struct {
	int form;					/* "VABp" */
	int ver;
	int id;
	unsigned int fsize;
	unsigned short reserved0;
	unsigned short ps;			/* programs */
	unsigned short ts;			/* tones */
	unsigned short vs;			/* VAGs */
	unsigned char mvol;
	unsigned char pan;
	unsigned char attr1;
	unsigned char attr2;
	unsigned int reserved1;
} VabHdr;

typedef struct {
	unsigned char tones;
	unsigned char mvol;
	unsigned char prior;
	unsigned char mode;
	unsigned char mpan;
	char reserved0;
	short attr;
	unsigned int reserved1;
	unsigned int reserved2;
} ProgAtr;

typedef struct {
	unsigned char prior;
	unsigned char mode;			/* bit 2: reverb */
	unsigned char vol;
	unsigned char pan;
	unsigned char center;		/* the note at which the VAG plays at 44.1 kHz */
	unsigned char shift;		/* fine tuning of center, 1/128 semitone */
	unsigned char min;
	unsigned char max;
	unsigned char vibW, vibT, porW, porT;
	unsigned char pbmin, pbmax;
	unsigned char reserved1, reserved2;
	unsigned short adsr1;
	unsigned short adsr2;
	short prog;
	short vag;					/* 1-based */
	short reserved[4];
} VagAtr;

_Static_assert(sizeof(VabHdr) == 32, "VabHdr");
_Static_assert(sizeof(ProgAtr) == 16, "ProgAtr");
_Static_assert(sizeof(VagAtr) == 32, "VagAtr");

#define VAB_FORM	0x56414270	/* "pBAV" in the file */

typedef struct {
	int used;					/* opened (header) */
	int loaded;					/* body in SPU RAM */
	VabHdr hdr;
	ProgAtr prog[SS_PROG_MAX];
	short toneBlock[SS_PROG_MAX];	/* the program's index into tone[], -1: no tones */
	VagAtr tone[SS_PROG_MAX][SS_TONE_MAX];
	unsigned int vagAddr[256];		/* SPU address of each VAG (1-based like VagAtr.vag) */
	unsigned int spuAddr, spuSize;	/* the body's area in SPU RAM */
} SsVab;

static SsVab s_vab[SS_VAB_MAX];

/* ---- voices ---- */

typedef struct {
	short vabId, prog, tone, note;
	short vol;					/* 0..127 after the bank/program/tone volumes, before the pan */
	short volL, volR;			/* the key-on's left/right (0..127) */
	short pan;					/* 0..127, 64 centre */
} SsVoice;

static SsVoice s_voice[SS_VOICE_MAX];
static int s_initDone;
static int s_mono;
static int s_reservedVoices = SS_VOICE_MAX;

/* TENCHU_SNDLOG=1 prints the banks and the key-ons */
static int snd_log(void)
{
	static int on = -1;
	if (on < 0) { const char* e = getenv("TENCHU_SNDLOG"); on = e && *e && *e != '0'; }
	return on;
}

static int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

/* ---- SPU RAM: first fit over the 16 banks ---- */

static int spu_alloc(unsigned int size, unsigned int* addr)
{
	unsigned int a = SPU_RAM_START;

	size = (size + 15) & ~15u;
	for (;;) {
		int moved = 0;
		for (int i = 0; i < SS_VAB_MAX; i++) {
			const SsVab* v = &s_vab[i];
			if (v->loaded && a < v->spuAddr + v->spuSize && v->spuAddr < a + size) {
				a = (v->spuAddr + v->spuSize + 15) & ~15u;
				moved = 1;
			}
		}
		if (!moved)
			break;
	}
	if (a + size > SPU_RAM_END)
		return 0;
	*addr = a;
	return 1;
}

/* ---- volume and pitch ---- */

/* the note → SPU pitch of a tone: the centre note (and fine shift) plays at 0x1000 */
static unsigned short note_pitch(const VagAtr* t, int note, int fine)
{
	const double semis = (double)(note - t->center) + (double)(fine + t->shift) / 128.0;
	const double p = 4096.0 * pow(2.0, semis / 12.0);
	return (unsigned short)clampi((int)(p + 0.5), 0, 0x3FFF);
}

/* the voice's SPU volumes from its volume, key-on left/right and pan */
static void voice_volume(const SsVoice* v, short* l, short* r)
{
	int left = v->vol * v->volL / 127;
	int right = v->vol * v->volR / 127;

	if (!s_mono) {
		if (v->pan < 64)
			right = right * v->pan / 63;
		else if (v->pan > 64)
			left = left * (127 - v->pan) / 63;
	} else {
		left = right = (left + right) / 2;
	}
	*l = (short)(clampi(left, 0, 127) * 0x3FFF / 127);
	*r = (short)(clampi(right, 0, 127) * 0x3FFF / 127);
}

static void voice_apply_volume(int vc)
{
	SpuVoiceAttr a;

	memset(&a, 0, sizeof(a));
	a.voice = SPU_VOICECH(vc);
	a.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_VOLMODEL | SPU_VOICE_VOLMODER;
	a.volmode.left = a.volmode.right = SPU_VOICE_DIRECT16;
	voice_volume(&s_voice[vc], &a.volume.left, &a.volume.right);
	SpuSetVoiceAttr(&a);
}

static const VagAtr* find_tone(short vabId, short prog, short tone)
{
	const SsVab* v;

	if (vabId < 0 || vabId >= SS_VAB_MAX || !s_vab[vabId].used || !s_vab[vabId].loaded)
		return NULL;
	v = &s_vab[vabId];
	if (prog < 0 || prog >= SS_PROG_MAX || v->toneBlock[prog] < 0)
		return NULL;
	/* NOTE: not checked against the program's tone count: Tenchu's banks count empty tone slots (VAG 0) */
	if (tone < 0 || tone >= SS_TONE_MAX)
		return NULL;
	return &v->tone[v->toneBlock[prog]][tone];
}

/* ---- banks ---- */

short SsVabOpenHead(unsigned char* addr, short vabid)
{
	SsVab* v;
	int blocks = 0;

	if (vabid >= SS_VAB_MAX)
		return -1;
	if (vabid < 0) {
		for (int i = 0; i < SS_VAB_MAX && vabid < 0; i++)	/* the lowest free id */
			if (!s_vab[i].used)
				vabid = (short)i;
		if (vabid < 0)
			return -1;
	} else if (s_vab[vabid].used) {
		return -1;
	}

	v = &s_vab[vabid];
	memset(v, 0, sizeof(*v));
	memcpy(&v->hdr, addr, sizeof(VabHdr));
	if (v->hdr.form != VAB_FORM || v->hdr.ps > SS_PROG_MAX || v->hdr.vs > 254) {
		fprintf(stderr, "libsnd: SsVabOpenHead: not a VAB header (form %08x)\n", (unsigned)v->hdr.form);
		return -1;
	}
	memcpy(v->prog, addr + sizeof(VabHdr), sizeof(v->prog));

	/* a 16-tone block for each program with tones, in program order */
	for (int p = 0; p < SS_PROG_MAX; p++) {
		if (v->prog[p].tones && blocks < v->hdr.ps) {
			v->toneBlock[p] = (short)blocks;
			memcpy(v->tone[blocks], addr + 0x820 + blocks * 0x200, 0x200);
			blocks++;
		} else {
			v->toneBlock[p] = -1;
		}
	}

	/* the VAG table: the size of each VAG >> 3; entry 0 is the (empty) VAG 0 */
	{
		const unsigned char* tab = addr + 0x820 + v->hdr.ps * 0x200;
		unsigned int ofs = 0;
		for (int i = 0; i < 256; i++) {
			v->vagAddr[i] = ofs;
			if (i <= v->hdr.vs)
				ofs += (unsigned int)(tab[i * 2] | tab[i * 2 + 1] << 8) << 3;
		}
		v->spuSize = ofs;
	}

	v->used = 1;
	if (snd_log())
		fprintf(stderr, "libsnd: VAB %d open: %d programs, %d tones, %d VAGs, %u bytes of samples\n", vabid, v->hdr.ps, v->hdr.ts, v->hdr.vs, v->spuSize);
	return vabid;
}

short SsVabTransBody(unsigned char* addr, short vabid)
{
	SsVab* v;

	if (vabid < 0 || vabid >= SS_VAB_MAX || !s_vab[vabid].used)
		return -1;
	v = &s_vab[vabid];
	if (v->loaded)
		return -1;
	if (!spu_alloc(v->spuSize, &v->spuAddr)) {
		fprintf(stderr, "libsnd: SsVabTransBody: no room in SPU RAM for %u bytes\n", v->spuSize);
		return -1;
	}
	for (int i = 0; i < 256; i++)
		v->vagAddr[i] += v->spuAddr;

	if (v->spuSize) {
		SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
		SpuSetTransferStartAddr(v->spuAddr);
		SpuWrite(addr, v->spuSize);
	}
	v->loaded = 1;
	if (snd_log())
		fprintf(stderr, "libsnd: VAB %d in SPU RAM at 0x%05X\n", vabid, v->spuAddr);
	return vabid;
}

short SsVabTransCompleted(short immediateFlag) { (void)immediateFlag; return 1; }	/* SpuWrite is a copy */

void SsVabClose(short vabid)
{
	if (vabid < 0 || vabid >= SS_VAB_MAX || !s_vab[vabid].used)
		return;
	/* voices still playing the bank: their samples go with it */
	for (int i = 0; i < SS_VOICE_MAX; i++)
		if (s_voice[i].vabId == vabid) {
			SpuSetKey(SPU_OFF, SPU_VOICECH(i));
			s_voice[i].vabId = -1;
		}
	s_vab[vabid].used = 0;
	s_vab[vabid].loaded = 0;
}

/* ---- system ---- */

void SsInit(void)
{
	/* libsnd's SsInit also starts the SPU (SpuInit); PsyCross's SpuInit would also drop the game's
	 * VSync callback (ResetCallback), so only the sound device is opened here */
	if (!s_initDone) {
		PsyX_SPUAL_InitSound();
		s_initDone = 1;
	}
	SpuSetKey(SPU_OFF, SPU_ALLCH);
	for (int i = 0; i < SS_VOICE_MAX; i++) {
		memset(&s_voice[i], 0, sizeof(s_voice[i]));
		s_voice[i].vabId = -1;
	}
	s_mono = 0;
	s_reservedVoices = SS_VOICE_MAX;
	SsSetMVol(0, 0);
}

/* The OpenAL device stays open (XA also goes through it); the next SsInit carries on with it */
void SsQuit(void) { SsUtAllKeyOff(0); }
void SsStart(void) {}		/* the sequencer tick: no sequences */
void SsEnd(void) {}
void SsSetTickMode(int tick_mode) { (void)tick_mode; }

void SsSetMVol(short voll, short volr)
{
	if (snd_log())
		fprintf(stderr, "libsnd: master volume %d/%d\n", voll, volr);
	SpuSetCommonMasterVolume((short)(clampi(voll, 0, 127) * 0x3FFF / 127), (short)(clampi(volr, 0, 127) * 0x3FFF / 127));
}

/* serial input 0 = the CD (XA sound); attribute 0 = mix, 1 = reverb: the mix is always on here */
void SsSetSerialAttr(char s_num, char attr, char mode) { (void)s_num; (void)attr; (void)mode; }
void SsSetSerialVol(char s_num, short voll, short volr)
{
	if (snd_log())
		fprintf(stderr, "libsnd: serial %d volume %d/%d\n", s_num, voll, volr);
	if (s_num == 0)
		SpuSetCommonCDVolume((short)(clampi(voll, 0, 127) * 0x7FFF / 127), (short)(clampi(volr, 0, 127) * 0x7FFF / 127));
}

static void update_all_volumes(void)
{
	for (int i = 0; i < SS_VOICE_MAX; i++)
		if (s_voice[i].vabId >= 0)
			voice_apply_volume(i);
}
void SsSetMono(void) { s_mono = 1; update_all_volumes(); }
void SsSetStereo(void) { s_mono = 0; update_all_volumes(); }

void SsSetReservedVoice(char voices) { s_reservedVoices = clampi(voices, 1, SS_VOICE_MAX); }

/* ---- utility (voice) functions ---- */

short SsUtKeyOnV(short voice, short vabId, short prog, short tone, short note, short fine, short voll, short volr)
{
	const VagAtr* t;
	const SsVab* v;
	SsVoice* sv;
	SpuVoiceAttr a;
	int pan;

	if (voice < 0 || voice >= SS_VOICE_MAX)
		return -1;
	t = find_tone(vabId, prog, tone);
	if (!t || t->vag <= 0 || t->vag > s_vab[vabId].hdr.vs)
		return -1;
	v = &s_vab[vabId];

	sv = &s_voice[voice];
	sv->vabId = vabId;
	sv->prog = prog;
	sv->tone = tone;
	sv->note = note;
	sv->vol = (short)(t->vol * v->prog[prog].mvol * v->hdr.mvol / (127 * 127));
	sv->volL = (short)clampi(voll, 0, 127);
	sv->volR = (short)clampi(volr, 0, 127);
	pan = t->pan + v->prog[prog].mpan + v->hdr.pan - 128;
	sv->pan = (short)clampi(pan, 0, 127);

	SpuSetKey(SPU_OFF, SPU_VOICECH(voice));

	memset(&a, 0, sizeof(a));
	a.voice = SPU_VOICECH(voice);
	a.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_VOLMODEL | SPU_VOICE_VOLMODER | SPU_VOICE_PITCH |
		SPU_VOICE_WDSA | SPU_VOICE_LSAX | SPU_VOICE_ADSR_ADSR1 | SPU_VOICE_ADSR_ADSR2;
	a.volmode.left = a.volmode.right = SPU_VOICE_DIRECT16;
	voice_volume(sv, &a.volume.left, &a.volume.right);
	a.pitch = note_pitch(t, note, fine);
	a.addr = v->vagAddr[t->vag];
	a.loop_addr = a.addr;		/* the VAG's own loop flags set the loop */
	a.adsr1 = t->adsr1;
	a.adsr2 = t->adsr2;
	SpuSetVoiceAttr(&a);
	SpuSetReverbVoice((t->mode & 4) ? SPU_ON : SPU_OFF, SPU_VOICECH(voice));
	SpuSetKey(SPU_ON, SPU_VOICECH(voice));
	if (snd_log())
		fprintf(stderr, "libsnd: key on voice %d: VAB %d prog %d tone %d (VAG %d at 0x%05X) note %d pitch 0x%04X vol %d/%d\n",
			voice, vabId, prog, tone, t->vag, a.addr, note, a.pitch, a.volume.left, a.volume.right);
	return voice;
}

/* a free voice (not playing) among the reserved ones, else the oldest-numbered one of the lowest priority:
 * here simply the first voice that is not playing, else voice 0 */
short SsUtKeyOn(short vabId, short prog, short tone, short note, short fine, short voll, short volr)
{
	char status[SS_VOICE_MAX];
	int vc = -1;

	if (!find_tone(vabId, prog, tone))
		return -1;
	SpuGetAllKeysStatus(status);
	for (int i = 0; i < s_reservedVoices; i++)
		if (!status[i]) { vc = i; break; }
	if (vc < 0)
		vc = 0;
	return SsUtKeyOnV((short)vc, vabId, prog, tone, note, fine, voll, volr);
}

short SsUtKeyOffV(short voice)
{
	if (voice < 0 || voice >= SS_VOICE_MAX)
		return -1;
	SpuSetKey(SPU_OFF, SPU_VOICECH(voice));
	return 0;
}

short SsUtKeyOff(short voice, short vabId, short prog, short tone, short note)
{
	SsVoice* sv;

	if (voice < 0 || voice >= SS_VOICE_MAX)
		return -1;
	sv = &s_voice[voice];
	if (sv->vabId != vabId || sv->prog != prog || sv->tone != tone || sv->note != note)
		return -1;
	SpuSetKey(SPU_OFF, SPU_VOICECH(voice));
	return 0;
}

void SsUtAllKeyOff(short mode)
{
	(void)mode;
	SpuSetKey(SPU_OFF, SPU_ALLCH);
}

short SsUtSetVVol(short vc, short voll, short volr)
{
	if (vc < 0 || vc >= SS_VOICE_MAX || s_voice[vc].vabId < 0)
		return -1;
	s_voice[vc].volL = (short)clampi(voll, 0, 127);
	s_voice[vc].volR = (short)clampi(volr, 0, 127);
	voice_apply_volume(vc);
	return 0;
}

short SsUtGetVVol(short vc, short* voll, short* volr)
{
	if (vc < 0 || vc >= SS_VOICE_MAX)
		return -1;
	if (voll) *voll = s_voice[vc].volL;
	if (volr) *volr = s_voice[vc].volR;
	return 0;
}

short SsUtChangePitch(short voice, short vabId, short prog, short old_note, short old_fine, short new_note, short new_fine)
{
	const VagAtr* t;

	(void)old_fine;
	if (voice < 0 || voice >= SS_VOICE_MAX)
		return -1;
	if (s_voice[voice].vabId != vabId || s_voice[voice].prog != prog || s_voice[voice].note != old_note)
		return -1;
	t = find_tone(vabId, prog, s_voice[voice].tone);
	if (!t)
		return -1;
	SpuSetVoicePitch(voice, note_pitch(t, new_note, new_fine));
	s_voice[voice].note = new_note;
	return 0;
}

short SsUtChangePan(short vc, short pan)
{
	if (vc < 0 || vc >= SS_VOICE_MAX || s_voice[vc].vabId < 0)
		return -1;
	s_voice[vc].pan = (short)clampi(pan, 0, 127);
	voice_apply_volume(vc);
	return 0;
}

/* pans from start_pan to end_pan over delta_time ticks. There is no libsnd tick here: the voice goes to
 * end_pan at once (Tenchu moves it in 1 tick) */
short SsUtAutoPan(short vc, short start_pan, short end_pan, short delta_time)
{
	(void)start_pan; (void)delta_time;
	return SsUtChangePan(vc, end_pan);
}

/* ---- dev-kit PC file server (PsyQ libsn): not present on a retail console, every call fails ---- */

int PCinit(void) { return -1; }
int PCopen(char* name, int flags, int perms) { (void)name; (void)flags; (void)perms; return -1; }
int PCcreat(char* name, int perms) { (void)name; (void)perms; return -1; }
int PClseek(int fd, int offset, int mode) { (void)fd; (void)offset; (void)mode; return -1; }
int PCread(int fd, char* buff, int len) { (void)fd; (void)buff; (void)len; return -1; }
int PCwrite(int fd, char* buff, int len) { (void)fd; (void)buff; (void)len; return -1; }
int PCclose(int fd) { (void)fd; return -1; }
