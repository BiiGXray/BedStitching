/* Copyright 2022 The MathWorks, Inc. */
/* builtinFFTW_lock.h file declares the methods
for locking and unlocking mechanism required during 
parallel codegen context while using built-in FFTW callback */

#ifndef CODER_BUILTINFFTW_LOCK_H
#define CODER_BUILTINFFTW_LOCK_H

#ifdef __cplusplus
extern "C" /* sbcheck:ok:extern-c*/ { 
#endif /* __cplusplus */
    
void coderBuiltinFFTWLock(void);
void coderBuiltinFFTWUnlock(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* CODER_BUILTINFFTW_LOCK_H */
