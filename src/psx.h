/* Psy-Q headers in the order the SDK requires, via PsyCross. Every game source file includes this. */
#ifndef TENCHU_PSX_H
#define TENCHU_PSX_H
#include <assert.h>          /* static_assert, used by PsyCross headers */
#include <stddef.h>
#include <types.h>
#include <libetc.h>
#include <libgte.h>
#include <libgpu.h>
#include <libcd.h>
#include <libspu.h>
#include <libpad.h>
#include <libmcrd.h>
#include <libapi.h>
#include "psyq/libgs.h"
#include "psyq/libsnd.h"

typedef RECT16 RECT;   /* PsyQ name; PsyCross calls it RECT16 */
#include <PsyX/PsyX_public.h>
#endif
