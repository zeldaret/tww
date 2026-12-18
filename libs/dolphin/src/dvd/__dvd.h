#ifndef _DOLPHIN_DVD_INTERNAL_H_
#define _DOLPHIN_DVD_INTERNAL_H_

#include <dolphin/dvd.h>

// dvd.c
void __DVDAudioBufferConfig(struct DVDCommandBlock * block, unsigned long enable, unsigned long size, void (* callback)(long, struct DVDCommandBlock *));
void __DVDPrepareResetAsync(DVDCBCallback callbac);

// dvdFatal.c
void __DVDStoreErrorCode(u32 error);
void __DVDPrintFatalMessage(void);

// dvdfs.c
extern struct OSThreadQueue __DVDThreadQueue;
extern u32 __DVDLongFileNameFlag;

void __DVDFSInit();

// dvdlow.c
void __DVDInitWA(void);
void __DVDInterruptHandler(short unused, OSContext * context);
void __DVDLowSetWAType(u32 type, u32 location);

// dvdqueue.c
void __DVDClearWaitingQueue();
int __DVDPushWaitingQueue(long prio, DVDCommandBlock * block);
DVDCommandBlock* __DVDPopWaitingQueue(void);
int __DVDCheckWaitingQueue();
int __DVDDequeueWaitingQueue(DVDCommandBlock * block);
int __DVDIsBlockInWaitingQueue(DVDCommandBlock * block);

// fstload.c
void __fstLoad();

#endif // _DOLPHIN_DVD_INTERNAL_H_
