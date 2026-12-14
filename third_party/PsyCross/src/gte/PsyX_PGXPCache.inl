/* Tenchu port: cache of precise GTE projections, keyed by the integer screen word (PsyX_pgxp_cache.h).

   Every RTPS/RTPT vertex is appended to a ring (sequence number = position) and linked into a hash chain of
   its SXY word. A polygon corner is matched by its packet xy. Two things guard against wrong matches:
   - age: only entries stored since the ordering table before the last one was drawn are used (the game
     builds an OT and draws it at the end of the frame, so its vertices are all newer than the previous OT);
   - one burst: two different vertices can land on the same integer pixel (a near and a far one, or a HUD
     corner that happens to sit on a projected vertex). The corners of one polygon were projected close
     together (the TMD renderers run RTPT/RTPS per polygon, the subdivider a few levels deep, model sorters
     per object), so among the candidates of every corner the set with the smallest spread of sequence
     numbers is taken, and a polygon whose corners lie more than MAX_SPREAD projections apart is drawn the
     old way. */
/* included by PsyX_GTE.cpp (a new .cpp would need every build dir re-configured: PsyCross globs its sources) */
#include "PsyX/PsyX_pgxp_cache.h"
#include "../platform.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

#define RING_BITS	16
#define RING_SIZE	(1u << RING_BITS)
#define BUCKET_BITS	14
#define MAX_CHAIN	32		// entries walked per corner
#define MAX_CAND	4		// candidates kept per corner
#define MAX_SPREAD	4096	// projections between the first and the last corner of one polygon
#define MAX_OFS		4.0f	// a precise position further than this from the integer one is not used

struct PgxpEntry
{
	unsigned int key, seq, prev, list;
	float sx, sy, z;
};

static PgxpEntry s_ring[RING_SIZE];
static unsigned int s_head[1u << BUCKET_BITS];
static unsigned int s_seq = 0;		// last sequence number handed out (0 = none)
static unsigned int s_list = 2;		// ordering tables drawn so far

static int s_enabled = -1;
static int s_stats = 0;
static unsigned int s_nPoly, s_nHit, s_nMiss, s_nSpread, s_nPartial;
static double s_time;		// seconds spent in Store/Resolve (TENCHU_PGXP_STATS only)

static inline double Now()
{
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ts.tv_sec + ts.tv_nsec * 1e-9;
}

static inline unsigned int Bucket(unsigned int key)
{
	return (key * 2654435761u) >> (32 - BUCKET_BITS);
}

extern "C" int PsyX_PGXP_Enabled(void)
{
	if (s_enabled < 0)
	{
		const char* e = getenv("TENCHU_PGXP");
		s_enabled = (e && !strcmp(e, "0")) ? 0 : 1;
		const char* st = getenv("TENCHU_PGXP_STATS");
		s_stats = st && atoi(st) > 0;
		eprintf("PGXP (sub-pixel vertices, perspective-correct textures): %s\n", s_enabled ? "on" : "off (TENCHU_PGXP=0)");
	}
	return s_enabled;
}

static void Store(unsigned int sxy, float sx, float sy, float z);

extern "C" void PsyX_PGXP_Store(unsigned int sxy, float sx, float sy, float z)
{
	if (!s_stats)
	{
		Store(sxy, sx, sy, z);
		return;
	}
	const double t = Now();
	Store(sxy, sx, sy, z);
	s_time += Now() - t;
}

static void Store(unsigned int sxy, float sx, float sy, float z)
{
	const unsigned int seq = ++s_seq;
	if (seq == 0)
	{
		// wrapped (after 2^32 vertices): forget everything
		memset(s_head, 0, sizeof(s_head));
		memset(s_ring, 0, sizeof(s_ring));
		s_seq = 0;
		return;
	}

	PgxpEntry& e = s_ring[seq & (RING_SIZE - 1)];
	const unsigned int b = Bucket(sxy);
	e.key = sxy;
	e.seq = seq;
	e.prev = s_head[b];
	e.list = s_list;
	e.sx = sx;
	e.sy = sy;
	e.z = z;
	s_head[b] = seq;
}

static inline const PgxpEntry* Get(unsigned int seq)
{
	if (seq == 0 || s_seq - seq >= RING_SIZE)
		return nullptr;
	const PgxpEntry* e = &s_ring[seq & (RING_SIZE - 1)];
	return e->seq == seq ? e : nullptr;
}

static inline unsigned int Dist(unsigned int a, unsigned int b)
{
	return a > b ? a - b : b - a;
}

static int Resolve(const short* const* xy, int n, float* dx, float* dy, float* w);

extern "C" int PsyX_PGXP_Resolve(const short* const* xy, int n, float* dx, float* dy, float* w)
{
	if (!s_stats)
		return Resolve(xy, n, dx, dy, w);
	const double t = Now();
	const int r = Resolve(xy, n, dx, dy, w);
	s_time += Now() - t;
	return r;
}

static int Resolve(const short* const* xy, int n, float* dx, float* dy, float* w)
{
	const PgxpEntry* cand[4][MAX_CAND];
	int count[4];
	int multi = 0, found = 0;

	s_nPoly++;

	for (int i = 0; i < n; i++)
	{
		const unsigned int key = (unsigned short)xy[i][0] | ((unsigned int)(unsigned short)xy[i][1] << 16);
		int c = 0;
		unsigned int s = s_head[Bucket(key)];
		for (int steps = 0; steps < MAX_CHAIN && c < MAX_CAND; steps++)
		{
			const PgxpEntry* e = Get(s);
			if (!e || e->list + 2 < s_list)
				break;		// the rest of the chain is older still
			if (e->key == key)
				cand[i][c++] = e;
			s = e->prev;
		}
		count[i] = c;
		multi |= c > 1;
		found += c > 0;
	}

	if (found < 2)
	{
		s_nMiss++;
		return 0;
	}

	// among the corners found, try every candidate as the anchor; the other corners take their candidate
	// nearest to it; the set with the smallest spread wins
	const PgxpEntry* pick[4] = { nullptr, nullptr, nullptr, nullptr };
	unsigned int spread = 0xffffffffu;
	for (int a = 0; a < n; a++)
	{
		for (int k = 0; k < count[a]; k++)
		{
			const unsigned int anchor = cand[a][k]->seq;
			const PgxpEntry* sel[4] = { nullptr, nullptr, nullptr, nullptr };
			unsigned int lo = anchor, hi = anchor;
			for (int i = 0; i < n; i++)
			{
				if (count[i] == 0)
					continue;
				const PgxpEntry* best = cand[i][0];
				for (int j = 1; j < count[i]; j++)
					if (Dist(cand[i][j]->seq, anchor) < Dist(best->seq, anchor))
						best = cand[i][j];
				sel[i] = best;
				if (best->seq < lo) lo = best->seq;
				if (best->seq > hi) hi = best->seq;
			}
			if (hi - lo < spread)
			{
				spread = hi - lo;
				memcpy(pick, sel, sizeof(sel));
			}
			if (!multi)
				break;		// one candidate per corner: one anchor is enough
		}
		if (!multi && spread != 0xffffffffu)
			break;
	}

	if (spread > MAX_SPREAD)
	{
		s_nSpread++;
		return 0;
	}

	found = 0;
	for (int i = 0; i < n; i++)
	{
		dx[i] = dy[i] = w[i] = 0.0f;
		if (!pick[i])
			continue;
		const float ox = pick[i]->sx - (float)xy[i][0];
		const float oy = pick[i]->sy - (float)xy[i][1];
		if (!(fabsf(ox) < MAX_OFS && fabsf(oy) < MAX_OFS && pick[i]->z > 0.0f))
			continue;
		dx[i] = ox;
		dy[i] = oy;
		w[i] = pick[i]->z;
		found++;
	}

	if (found == n)
	{
		s_nHit++;
		return 1;
	}
	if (found < 2)
	{
		s_nMiss++;
		return 0;
	}

	// some corners have no precise source (too near the camera, moved by the game): the found ones still get
	// their exact position, so the edges they share with precise neighbours match, but the polygon stays affine
	// (W of some corners only would be wrong)
	for (int i = 0; i < n; i++)
		w[i] = 0.0f;
	s_nPartial++;
	return 1;
}

/* ---------------------------------------------------------------------------------------------------------- */
/* Float shadows of GTE matrices (PsyX_PGXP_ShadowMatrix): the game's libgs builds its camera with 12-bit angles,
   table sines and >>12 products; libgs_pgxp.c computes the same matrices in double and registers them under the
   integer matrix. When RTPS/RTPT runs with a registered matrix in the GTE, the precise position uses the double
   one. A rotation registered as a camera (rotOnly) also serves matrices with that rotation and any translation. */

#define SHADOW_BITS		12
#define SHADOW_PROBE	8

struct PgxpShadow
{
	short m[9];
	int t[3];
	unsigned int list, id, used;
	double r[9], tr[3];
};

static PgxpShadow s_shadow[1u << SHADOW_BITS];
static PgxpShadow s_rotShadow[64];
static unsigned int s_shadowGen = 1;
static unsigned int s_nShadowHit, s_nShadowRot, s_nShadowMiss;

static inline unsigned int ShadowHash(const short* m, const int* t)
{
	unsigned int h = 2166136261u;
	for (int i = 0; i < 9; i++) h = (h ^ (unsigned short)m[i]) * 16777619u;
	if (t)
		for (int i = 0; i < 3; i++) h = (h ^ (unsigned int)t[i]) * 16777619u;
	return h;
}

static inline bool ShadowKeyEq(const PgxpShadow& e, const short* m, const int* t)
{
	return e.used && !memcmp(e.m, m, sizeof(e.m)) && (!t || !memcmp(e.t, t, sizeof(e.t)));
}

static void ShadowPut(PgxpShadow* table, unsigned int mask, const short* m, const int* t, const double* r, const double* tr, unsigned int id)
{
	const unsigned int h = ShadowHash(m, t);
	PgxpShadow* slot = nullptr;
	for (unsigned int k = 0; k < SHADOW_PROBE; k++)
	{
		PgxpShadow& e = table[(h + k) & mask];
		if (ShadowKeyEq(e, m, t) || !e.used || e.list + 2 < s_list)
		{
			slot = &e;
			break;
		}
	}
	if (!slot)
		slot = &table[h & mask];

	memcpy(slot->m, m, sizeof(slot->m));
	if (t) memcpy(slot->t, t, sizeof(slot->t)); else memset(slot->t, 0, sizeof(slot->t));
	memcpy(slot->r, r, sizeof(slot->r));
	memcpy(slot->tr, tr, sizeof(slot->tr));
	slot->list = s_list;
	slot->id = id;
	slot->used = 1;
	s_shadowGen++;
}

static const PgxpShadow* ShadowGet(const PgxpShadow* table, unsigned int mask, const short* m, const int* t)
{
	const unsigned int h = ShadowHash(m, t);
	for (unsigned int k = 0; k < SHADOW_PROBE; k++)
	{
		const PgxpShadow& e = table[(h + k) & mask];
		if (!e.used)
			return nullptr;
		if (ShadowKeyEq(e, m, t))
			return e.list + 2 >= s_list ? &e : nullptr;
	}
	return nullptr;
}

extern "C" void PsyX_PGXP_ShadowMatrix(const short* m, const int* t, const double* r, const double* tr, unsigned int id, int camera)
{
	if (!PsyX_PGXP_Enabled())
		return;
	ShadowPut(s_shadow, (1u << SHADOW_BITS) - 1, m, t, r, tr, id);
	if (camera)
		ShadowPut(s_rotShadow, 63, m, nullptr, r, tr, id);
}

/* the view-space position of model vertex v with the GTE's matrix (m, t): from its shadow if it has one.
   Returns 0 (x/y/z untouched) without one; *id = the shadow's tag */
static int ShadowTransform(const short* m, const int* t, const int* v, double* x, double* y, double* z, unsigned int* id)
{
	static short lastM[9];
	static int lastT[3];
	static unsigned int lastGen = 0;
	static const PgxpShadow* lastFull = nullptr;
	static const PgxpShadow* lastRot = nullptr;

	if (lastGen != s_shadowGen || memcmp(lastM, m, sizeof(lastM)) || memcmp(lastT, t, sizeof(lastT)))
	{
		memcpy(lastM, m, sizeof(lastM));
		memcpy(lastT, t, sizeof(lastT));
		lastGen = s_shadowGen;
		lastFull = ShadowGet(s_shadow, (1u << SHADOW_BITS) - 1, m, t);
		lastRot = lastFull ? nullptr : ShadowGet(s_rotShadow, 63, m, nullptr);
	}

	const PgxpShadow* s = lastFull ? lastFull : lastRot;
	if (!s)
	{
		s_nShadowMiss++;
		return 0;
	}

	const double* r = s->r;
	double tx, ty, tz;
	if (lastFull)
	{
		tx = s->tr[0]; ty = s->tr[1]; tz = s->tr[2];
		s_nShadowHit++;
	}
	else
	{
		tx = t[0]; ty = t[1]; tz = t[2];		// camera rotation, the game's own translation
		s_nShadowRot++;
	}
	*x = r[0] * v[0] + r[1] * v[1] + r[2] * v[2] + tx;
	*y = r[3] * v[0] + r[4] * v[1] + r[5] * v[2] + ty;
	*z = r[6] * v[0] + r[7] * v[1] + r[8] * v[2] + tz;
	*id = s->id;
	return 1;
}

/* TENCHU_PGXP_LOG=<file> (+ TENCHU_PGXP_LOG_LISTS=<first>-<last>): every stored vertex as a binary record, for
   measuring jitter (scratchpad tools) */
struct PgxpLogRec
{
	unsigned int list, id;
	short vx, vy, vz, sx, sy, pad;
	float fx1, fy1, fx2, fy2;	// precise with the GTE's integer matrix / with the shadow (= 1 without)
};

static FILE* s_logFile = nullptr;
static unsigned int s_logFirst = 0, s_logLast = 0;
static int s_logInit = 0;

static void PGXP_Log(unsigned int id, const int* v, int sx, int sy, double fx1, double fy1, double fx2, double fy2)
{
	if (!s_logInit)
	{
		s_logInit = 1;
		const char* f = getenv("TENCHU_PGXP_LOG");
		const char* l = getenv("TENCHU_PGXP_LOG_LISTS");
		if (f && *f)
		{
			s_logFile = fopen(f, "wb");
			s_logFirst = 0; s_logLast = 0xffffffffu;
			if (l) sscanf(l, "%u-%u", &s_logFirst, &s_logLast);
		}
	}
	if (!s_logFile || s_list < s_logFirst || s_list > s_logLast)
		return;
	PgxpLogRec r = { s_list, id, (short)v[0], (short)v[1], (short)v[2], (short)sx, (short)sy, 0,
		(float)fx1, (float)fy1, (float)fx2, (float)fy2 };
	fwrite(&r, sizeof(r), 1, s_logFile);
}

extern "C" void PsyX_PGXP_NextList(void)
{
	s_list++;
	if (s_logFile)
		fflush(s_logFile);

	if (s_stats && (s_list % 300) == 0)
	{
		eprintf("PGXP: %u polygons, %u precise, %u partly (affine), %u not found, %u corners too far apart; vertices: %u with a float matrix, %u float camera rotation, %u integer matrix; %.1f ms in the cache (300 lists, timer included)\n",
			s_nPoly, s_nHit, s_nPartial, s_nMiss, s_nSpread, s_nShadowHit, s_nShadowRot, s_nShadowMiss, s_time * 1000.0);
		s_nPoly = s_nHit = s_nMiss = s_nSpread = s_nPartial = 0;
		s_nShadowHit = s_nShadowRot = s_nShadowMiss = 0;
		s_time = 0.0;
	}
}
