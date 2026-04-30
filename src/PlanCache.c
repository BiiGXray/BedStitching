/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * PlanCache.c
 *
 * Code generation for function 'PlanCache'
 *
 */

/* Include files */
#include "PlanCache.h"
#include "BoundedArray.h"
#include "get_rotZ_internal_types.h"
#include "rt_nonfinite.h"
#include "fftw3.h"

/* Function Definitions */
int PlanCache_findPlan(const d_coder_internal_fft_fftw_PlanC *obj,
                       int aPlanSpec_fRank, int aPlanSpec_fSign,
                       unsigned int aPlanSpec_fFlags, int aPlanSpec_fXAlignment,
                       int aPlanSpec_fYAlignment,
                       unsigned char aPlanSpec_fAlgorithm,
                       const int aPlanSpec_fIODims_fSize[2],
                       const fftw_iodim aPlanSpec_fIODims_fData[4],
                       const int aPlanSpec_fHowManyIODims_fSize[2],
                       const fftw_iodim aPlanSpec_fHowManyIODims_fData[4])
{
  int b_idx;
  int idx;
  b_idx = 0;
  int exitg1;
  do {
    exitg1 = 0;
    if (b_idx < 8) {
      idx = b_idx + 1;
      if ((!obj->Plans[b_idx].Empty) &&
          (obj->Plans[b_idx].PlanSpec.fRank == aPlanSpec_fRank) &&
          (obj->Plans[b_idx].PlanSpec.fHowManyRank == 0) &&
          (obj->Plans[b_idx].PlanSpec.fSign == aPlanSpec_fSign) &&
          (obj->Plans[b_idx].PlanSpec.fFlags == aPlanSpec_fFlags) &&
          (obj->Plans[b_idx].PlanSpec.fXAlignment == aPlanSpec_fXAlignment) &&
          (obj->Plans[b_idx].PlanSpec.fYAlignment == aPlanSpec_fYAlignment) &&
          (obj->Plans[b_idx].PlanSpec.fAlgorithm == aPlanSpec_fAlgorithm) &&
          BoundedArray_isequal(obj->Plans[b_idx].PlanSpec.fIODims.fSize,
                               obj->Plans[b_idx].PlanSpec.fIODims.fData,
                               aPlanSpec_fIODims_fSize,
                               aPlanSpec_fIODims_fData) &&
          BoundedArray_isequal(obj->Plans[b_idx].PlanSpec.fHowManyIODims.fSize,
                               obj->Plans[b_idx].PlanSpec.fHowManyIODims.fData,
                               aPlanSpec_fHowManyIODims_fSize,
                               aPlanSpec_fHowManyIODims_fData)) {
        exitg1 = 1;
      } else {
        b_idx++;
      }
    } else {
      idx = 0;
      exitg1 = 1;
    }
  } while (exitg1 == 0);
  return idx;
}

int b_PlanCache_findPlan(const f_coder_internal_fft_fftw_PlanC *obj,
                         int aPlanSpec_fSign, unsigned int aPlanSpec_fFlags,
                         int aPlanSpec_fXAlignment, int aPlanSpec_fYAlignment,
                         unsigned char aPlanSpec_fAlgorithm,
                         const int aPlanSpec_fIODims_fSize[2],
                         const fftwf_iodim aPlanSpec_fIODims_fData[4],
                         const int aPlanSpec_fHowManyIODims_fSize[2],
                         const fftwf_iodim aPlanSpec_fHowManyIODims_fData[4])
{
  int b_idx;
  int idx;
  b_idx = 0;
  int exitg1;
  do {
    exitg1 = 0;
    if (b_idx < 8) {
      idx = b_idx + 1;
      if ((!obj->Plans[b_idx].Empty) &&
          (obj->Plans[b_idx].PlanSpec.fRank == 3) &&
          (obj->Plans[b_idx].PlanSpec.fHowManyRank == 0) &&
          (obj->Plans[b_idx].PlanSpec.fSign == aPlanSpec_fSign) &&
          (obj->Plans[b_idx].PlanSpec.fFlags == aPlanSpec_fFlags) &&
          (obj->Plans[b_idx].PlanSpec.fXAlignment == aPlanSpec_fXAlignment) &&
          (obj->Plans[b_idx].PlanSpec.fYAlignment == aPlanSpec_fYAlignment) &&
          (obj->Plans[b_idx].PlanSpec.fAlgorithm == aPlanSpec_fAlgorithm) &&
          b_BoundedArray_isequal(obj->Plans[b_idx].PlanSpec.fIODims.fSize,
                                 obj->Plans[b_idx].PlanSpec.fIODims.fData,
                                 aPlanSpec_fIODims_fSize,
                                 aPlanSpec_fIODims_fData) &&
          b_BoundedArray_isequal(
              obj->Plans[b_idx].PlanSpec.fHowManyIODims.fSize,
              obj->Plans[b_idx].PlanSpec.fHowManyIODims.fData,
              aPlanSpec_fHowManyIODims_fSize, aPlanSpec_fHowManyIODims_fData)) {
        exitg1 = 1;
      } else {
        b_idx++;
      }
    } else {
      idx = 0;
      exitg1 = 1;
    }
  } while (exitg1 == 0);
  return idx;
}

/* End of code generation (PlanCache.c) */
