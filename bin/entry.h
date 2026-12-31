#ifndef PL_ENTRY_H_EF151756
#define PL_ENTRY_H_EF151756

#include <stdint.h>
#include <stddef.h>

#define PL_BUILD "rembg-2026-da87339d"
#define PL_VER "2.0.100"

struct pl_module;

int pl_init(void);
void pl_cleanup(void);
const char *pl_version(void);

#endif
