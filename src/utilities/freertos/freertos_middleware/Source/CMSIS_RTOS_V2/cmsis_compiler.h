/* Minimal cmsis_compiler.h to satisfy cmsis_os2.c includes in this repo */
#ifndef CMSIS_COMPILER_H
#define CMSIS_COMPILER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* Basic compiler abstraction macros used by CMSIS wrapper */
#ifndef __ASM
#define __ASM __asm
#endif

#ifndef __INLINE
#define __INLINE inline
#endif

#ifndef __STATIC_INLINE
#define __STATIC_INLINE static inline
#endif

#ifndef __WEAK
#define __WEAK __attribute__((weak))
#endif

#ifndef __NO_RETURN
#define __NO_RETURN __attribute__((noreturn))
#endif

#ifdef __cplusplus
}
#endif

#endif /* CMSIS_COMPILER_H */
