/* libcd functions PsyCross does not provide. */
#include <types.h>
#include <libcd.h>

/* Clear pending CD commands/results. PsyCross's CD access is synchronous: nothing is ever pending. */
void CdFlush(void) {}

/* Sector-ready poll used for streaming. PsyCross reads synchronously (CdRead + CdReadSync), so there is
 * never a sector waiting here; report "no interrupt". */
int CdReady(int mode, u_char* result)
{
    (void)mode; (void)result;
    return CdlNoIntr;
}
