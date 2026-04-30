/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * PlanCache.h
 *
 * Code generation for function 'PlanCache'
 *
 */

#ifndef PLANCACHE_H
#define PLANCACHE_H

/* Include files */
#include "get_rotZ_internal_types.h"
#include "rtwtypes.h"
#include "fftw3.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
int PlanCache_findPlan(const d_coder_internal_fft_fftw_PlanC *obj,
                       int aPlanSpec_fRank, int aPlanSpec_fSign,
                       unsigned int aPlanSpec_fFlags, int aPlanSpec_fXAlignment,
                       int aPlanSpec_fYAlignment,
                       unsigned char aPlanSpec_fAlgorithm,
                       const int aPlanSpec_fIODims_fSize[2],
                       const fftw_iodim aPlanSpec_fIODims_fData[4],
                       const int aPlanSpec_fHowManyIODims_fSize[2],
                       const fftw_iodim aPlanSpec_fHowManyIODims_fData[4]);

int b_PlanCache_findPlan(const f_coder_internal_fft_fftw_PlanC *obj,
                         int aPlanSpec_fSign, unsigned int aPlanSpec_fFlags,
                         int aPlanSpec_fXAlignment, int aPlanSpec_fYAlignment,
                         unsigned char aPlanSpec_fAlgorithm,
                         const int aPlanSpec_fIODims_fSize[2],
                         const fftwf_iodim aPlanSpec_fIODims_fData[4],
                         const int aPlanSpec_fHowManyIODims_fSize[2],
                         const fftwf_iodim aPlanSpec_fHowManyIODims_fData[4]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (PlanCache.h) */
