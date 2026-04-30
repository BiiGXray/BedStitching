/* Copyright 2022 The MathWorks, Inc. */
/* builtinFFTW_lock.c contains the definitions of the 
locking and unlocking methods required during parallel 
codegen context while using built-in FFTW callback */

#include "coder_builtinFFTW_lock.h"

#ifdef _OPENMP
#include "omp.h"
static omp_lock_t lockVar;
static int lockVarInitialized = 0;

static void ensure_lock_initialized() {
    #pragma omp flush
    if(!lockVarInitialized) {
        #pragma omp critical
        {
            if(!lockVarInitialized) {
                omp_init_lock(&lockVar);
                lockVarInitialized = 1;
            }
        } /* Implied omp flush at exit to loop */
    }
}
#endif

void coderBuiltinFFTWLock(void)
{
    #ifdef _OPENMP
    ensure_lock_initialized();
    omp_set_lock(&lockVar);
    #endif
}

void coderBuiltinFFTWUnlock(void)
{
    #ifdef _OPENMP
    omp_unset_lock(&lockVar);
    #endif
}
