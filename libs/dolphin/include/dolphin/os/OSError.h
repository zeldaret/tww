#ifndef OSERROR_H
#define OSERROR_H

#include "dolphin/types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct OSContext OSContext;

extern u32 __OSFpscrEnableBits;
typedef u16 OSError;

#define OS_ERROR_SYSTEM_RESET 0
#define OS_ERROR_MACHINE_CHECK 1
#define OS_ERROR_DSI 2
#define OS_ERROR_ISI 3
#define OS_ERROR_INTERRUPT 4
#define OS_ERROR_ALIGNMENT 5
#define OS_ERROR_PROGRAM 6
#define OS_ERROR_FLOATING_POINT 7
#define OS_ERROR_DECREMENTER 8
#define OS_ERROR_SYSTEM_CALL 9
#define OS_ERROR_TRACE 10
#define OS_ERROR_PERFORMANCE_MONITOR 11
#define OS_ERROR_BREAKPOINT 12
#define OS_ERROR_RESERVED 13
#define OS_ERROR_THERMAL_INTERRUPT 14
#define OS_ERROR_MEMORY_PROTECTION 15
#define OS_ERROR_FLOATING_POINT_EXCEPTION 16

typedef enum {
    __OS_EXCEPTION_SYSTEM_RESET,
    __OS_EXCEPTION_MACHINE_CHECK,
    __OS_EXCEPTION_DSI,
    __OS_EXCEPTION_ISI,
    __OS_EXCEPTION_EXTERNAL_INTERRUPT,
    __OS_EXCEPTION_ALIGNMENT,
    __OS_EXCEPTION_PROGRAM,
    __OS_EXCEPTION_FLOATING_POINT,
    __OS_EXCEPTION_DECREMENTER,
    __OS_EXCEPTION_SYSTEM_CALL,
    __OS_EXCEPTION_TRACE,
    __OS_EXCEPTION_PERFORMACE_MONITOR,
    __OS_EXCEPTION_BREAKPOINT,
    __OS_EXCEPTION_SYSTEM_INTERRUPT,
    __OS_EXCEPTION_THERMAL_INTERRUPT,
    __OS_EXCEPTION_MEMORY_PROTECTION,
    __OS_EXCEPTION_FLOATING_POINT_EXCEPTION,
    EXCEPTION_MAX,
} OSException;

typedef u8 __OSException;

typedef void (*OSErrorHandler)(OSError error, OSContext* context, ...);

OSErrorHandler OSSetErrorHandler(OSError error, OSErrorHandler handler);
void __OSUnhandledException(__OSException exception, OSContext* context, u32 dsisr, u32 dar);

#ifdef __cplusplus
};
#endif

#endif /* OSERROR_H */
