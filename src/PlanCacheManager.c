/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * PlanCacheManager.c
 *
 * Code generation for function 'PlanCacheManager'
 *
 */

/* Include files */
#include "PlanCacheManager.h"
#include "get_rotZ_data.h"
#include "get_rotZ_internal_types.h"
#include "rt_nonfinite.h"
#include "coder_builtinFFTW_lock.h"
#include "fftw3.h"

/* Variable Definitions */
static bool cache_not_empty;

static bool b_cache_not_empty;

/* Function Definitions */
d_coder_internal_fft_fftw_PlanC *c_getSingletonDoubleBoundedArra(void)
{
  static d_coder_internal_fft_fftw_PlanC cache;
  c_coder_internal_fft_fftw_PlanC expl_temp;
  int jtilecol;
  if (!cache_not_empty) {
    fftw_plan emptyEntry_Plan;
    int alignmentEg;
    int emptyEntry_PlanSpec_fSign;
    int emptyEntry_PlanSpec_fXAlignment;
    emptyEntry_Plan = NULL;
    emptyEntry_PlanSpec_fSign = FFTW_BACKWARD;
    alignmentEg = 0;
    emptyEntry_PlanSpec_fXAlignment = fftw_alignment_of((double *)&alignmentEg);
    alignmentEg = fftw_alignment_of((double *)&alignmentEg);
    expl_temp.PlanSpec.fIODims.fData[1] = r;
    expl_temp.PlanSpec.fIODims.fData[2] = r;
    expl_temp.PlanSpec.fIODims.fData[3] = r;
    expl_temp.PlanSpec.fIODims.fData[0] = r;
    expl_temp.PlanSpec.fHowManyIODims.fData[1] = r;
    expl_temp.PlanSpec.fHowManyIODims.fData[2] = r;
    expl_temp.PlanSpec.fHowManyIODims.fData[3] = r;
    expl_temp.PlanSpec.fHowManyIODims.fData[0] = r;
    expl_temp.Empty = true;
    expl_temp.Plan = emptyEntry_Plan;
    expl_temp.PlanSpec.fRank = 0;
    expl_temp.PlanSpec.fHowManyRank = 0;
    expl_temp.PlanSpec.fSign = emptyEntry_PlanSpec_fSign;
    expl_temp.PlanSpec.fFlags = (unsigned int)FFTW_MEASURE;
    expl_temp.PlanSpec.fXAlignment = emptyEntry_PlanSpec_fXAlignment;
    expl_temp.PlanSpec.fYAlignment = alignmentEg;
    expl_temp.PlanSpec.fAlgorithm = 1U;
    expl_temp.Epoch = 0U;
    expl_temp.PlanSpec.fIODims.fSize[0] = 1;
    expl_temp.PlanSpec.fHowManyIODims.fSize[0] = 1;
    expl_temp.PlanSpec.fIODims.fSize[1] = 1;
    expl_temp.PlanSpec.fHowManyIODims.fSize[1] = 1;
    for (jtilecol = 0; jtilecol < 8; jtilecol++) {
      cache.Plans[jtilecol] = expl_temp;
    }
    cache.CurrentEpoch = 0U;
    cache_not_empty = true;
  }
  return &cache;
}

f_coder_internal_fft_fftw_PlanC *c_getSingletonSingleBoundedArra(void)
{
  static f_coder_internal_fft_fftw_PlanC cache;
  e_coder_internal_fft_fftw_PlanC expl_temp;
  int jtilecol;
  if (!b_cache_not_empty) {
    fftwf_plan emptyEntry_Plan;
    int alignmentEg;
    int emptyEntry_PlanSpec_fSign;
    int emptyEntry_PlanSpec_fXAlignment;
    emptyEntry_Plan = NULL;
    emptyEntry_PlanSpec_fSign = FFTW_BACKWARD;
    alignmentEg = 0;
    emptyEntry_PlanSpec_fXAlignment = fftwf_alignment_of((float *)&alignmentEg);
    alignmentEg = fftwf_alignment_of((float *)&alignmentEg);
    expl_temp.PlanSpec.fIODims.fData[1] = r1;
    expl_temp.PlanSpec.fIODims.fData[2] = r1;
    expl_temp.PlanSpec.fIODims.fData[3] = r1;
    expl_temp.PlanSpec.fIODims.fData[0] = r1;
    expl_temp.PlanSpec.fHowManyIODims.fData[1] = r1;
    expl_temp.PlanSpec.fHowManyIODims.fData[2] = r1;
    expl_temp.PlanSpec.fHowManyIODims.fData[3] = r1;
    expl_temp.PlanSpec.fHowManyIODims.fData[0] = r1;
    expl_temp.Empty = true;
    expl_temp.Plan = emptyEntry_Plan;
    expl_temp.PlanSpec.fRank = 0;
    expl_temp.PlanSpec.fHowManyRank = 0;
    expl_temp.PlanSpec.fSign = emptyEntry_PlanSpec_fSign;
    expl_temp.PlanSpec.fFlags = (unsigned int)FFTW_MEASURE;
    expl_temp.PlanSpec.fXAlignment = emptyEntry_PlanSpec_fXAlignment;
    expl_temp.PlanSpec.fYAlignment = alignmentEg;
    expl_temp.PlanSpec.fAlgorithm = 1U;
    expl_temp.Epoch = 0U;
    expl_temp.PlanSpec.fIODims.fSize[0] = 1;
    expl_temp.PlanSpec.fHowManyIODims.fSize[0] = 1;
    expl_temp.PlanSpec.fIODims.fSize[1] = 1;
    expl_temp.PlanSpec.fHowManyIODims.fSize[1] = 1;
    for (jtilecol = 0; jtilecol < 8; jtilecol++) {
      cache.Plans[jtilecol] = expl_temp;
    }
    cache.CurrentEpoch = 0U;
    b_cache_not_empty = true;
  }
  return &cache;
}

void d_getSingletonDoubleBoundedArra(void)
{
  cache_not_empty = false;
}

void d_getSingletonSingleBoundedArra(void)
{
  b_cache_not_empty = false;
}

void deallocateCacheManager(void)
{
  d_coder_internal_fft_fftw_PlanC *obj;
  f_coder_internal_fft_fftw_PlanC *b_obj;
  int idx;
  bool obj_Empty;
  obj = c_getSingletonDoubleBoundedArra();
  for (idx = 0; idx < 8; idx++) {
    fftw_plan obj_Plan;
    obj_Empty = obj->Plans[idx].Empty;
    obj_Plan = obj->Plans[idx].Plan;
    if (!obj_Empty) {
      fftw_destroy_plan(obj_Plan);
    }
  }
  b_obj = c_getSingletonSingleBoundedArra();
  for (idx = 0; idx < 8; idx++) {
    fftwf_plan b_obj_Plan;
    obj_Empty = b_obj->Plans[idx].Empty;
    b_obj_Plan = b_obj->Plans[idx].Plan;
    if (!obj_Empty) {
      fftwf_destroy_plan(b_obj_Plan);
    }
  }
}

/* End of code generation (PlanCacheManager.c) */
