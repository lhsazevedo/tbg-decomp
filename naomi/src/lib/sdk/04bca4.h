/* 8c04bca4: still asm (naomi/asm/lib/sdk/04bca4.src). */
#ifndef _04BCA4_H
#define _04BCA4_H

#include <shinobi.h>

/* runs a GD command */
void FUN_8c04bca4(Uint32 *prm, void *work, Sint32 cmd);
void FUN_8c04bdac(void);
/* try-lock (TAS.B): 0 if taken */
Sint32 FUN_8c04be5c(void);
void FUN_8c04be6a(void);

#endif /* _04BCA4_H */
