/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * StandaloneFFTW3Interface.c
 *
 * Code generation for function 'StandaloneFFTW3Interface'
 *
 */

/* Include files */
#include "StandaloneFFTW3Interface.h"
#include "PlanCache.h"
#include "PlanCacheManager.h"
#include "get_rotZ_data.h"
#include "get_rotZ_internal_types.h"
#include "get_rotZ_types.h"
#include "rt_nonfinite.h"
#include "coder_builtinFFTW_lock.h"
#include "fftw3.h"

/* Function Definitions */
fftw_plan c_StandaloneFFTW3Interface_getC(const fftw_iodim iodims[3],
                                          int b_sign, unsigned int flags,
                                          const emxArray_real_T *x,
                                          const emxArray_creal_T *y)
{
  fftw_plan result;
  int spec_fXAlignment;
  int spec_fYAlignment;
  c_coder_internal_fft_fftw_PlanC expl_temp;
  d_coder_internal_fft_fftw_PlanC *cache;
  const creal_T *y_data;
  const double *x_data;
  int idx;
  unsigned int q0;
  y_data = y->data;
  x_data = x->data;
  cache = c_getSingletonDoubleBoundedArra();
  if (cache->CurrentEpoch != MAX_uint32_T) {
    unsigned int qY;
    q0 = cache->CurrentEpoch;
    qY = q0 + 1U;
    if (q0 + 1U < q0) {
      qY = MAX_uint32_T;
    }
    cache->CurrentEpoch = qY;
  } else {
    cache->CurrentEpoch = 1U;
    for (idx = 0; idx < 8; idx++) {
      if (!cache->Plans[idx].Empty) {
        cache->Plans[idx].Epoch = 0U;
      }
    }
  }
  spec_fXAlignment = fftw_alignment_of((double *)&x_data[0]);
  spec_fYAlignment = fftw_alignment_of((double *)&y_data[0]);
  expl_temp.PlanSpec.fIODims.fSize[0] = 1;
  expl_temp.PlanSpec.fIODims.fSize[1] = 3;
  expl_temp.PlanSpec.fIODims.fData[3] = r;
  expl_temp.PlanSpec.fIODims.fData[0] = iodims[0];
  expl_temp.PlanSpec.fIODims.fData[1] = iodims[1];
  expl_temp.PlanSpec.fIODims.fData[2] = iodims[2];
  expl_temp.PlanSpec.fHowManyIODims.fSize[0] = 1;
  expl_temp.PlanSpec.fHowManyIODims.fSize[1] = 0;
  expl_temp.PlanSpec.fHowManyIODims.fData[0] = r;
  expl_temp.PlanSpec.fHowManyIODims.fData[1] = r;
  expl_temp.PlanSpec.fHowManyIODims.fData[2] = r;
  expl_temp.PlanSpec.fHowManyIODims.fData[3] = r;
  idx = PlanCache_findPlan(
      cache, 3, b_sign, flags, spec_fXAlignment, spec_fYAlignment, 0U,
      expl_temp.PlanSpec.fIODims.fSize, expl_temp.PlanSpec.fIODims.fData,
      expl_temp.PlanSpec.fHowManyIODims.fSize,
      expl_temp.PlanSpec.fHowManyIODims.fData);
  if (idx != 0) {
    cache->Plans[idx - 1].Epoch = cache->CurrentEpoch;
    result = cache->Plans[idx - 1].Plan;
  } else {
    fftw_plan obj_Plan;
    c_coder_internal_fft_fftw_PlanC b_expl_temp;
    fftw_iodim result_data[4];
    int lruIndex;
    lruIndex = -1;
    idx = 0;
    int exitg1;
    do {
      exitg1 = 0;
      if (idx < 8) {
        if (cache->Plans[idx].Empty) {
          exitg1 = 1;
        } else {
          if (lruIndex + 1 == 0) {
            lruIndex = idx;
          } else if (cache->Plans[idx].Epoch < cache->Plans[lruIndex].Epoch) {
            lruIndex = idx;
          }
          idx++;
        }
      } else {
        idx = lruIndex;
        exitg1 = 1;
      }
    } while (exitg1 == 0);
    b_expl_temp = cache->Plans[idx];
    if (!b_expl_temp.Empty) {
      fftw_destroy_plan(b_expl_temp.Plan);
    }
    q0 = cache->CurrentEpoch;
    result_data[0] = iodims[0];
    result_data[1] = iodims[1];
    result_data[2] = iodims[2];
    obj_Plan = fftw_plan_guru_dft_r2c(3, &result_data[0], 0, &result_data[0],
                                      (double *)&x_data[0],
                                      (fftw_complex *)&y_data[0], flags);
    expl_temp.Empty = false;
    expl_temp.Plan = obj_Plan;
    expl_temp.PlanSpec.fRank = 3;
    expl_temp.PlanSpec.fHowManyRank = 0;
    expl_temp.PlanSpec.fSign = b_sign;
    expl_temp.PlanSpec.fFlags = flags;
    expl_temp.PlanSpec.fXAlignment = spec_fXAlignment;
    expl_temp.PlanSpec.fYAlignment = spec_fYAlignment;
    expl_temp.PlanSpec.fAlgorithm = 0U;
    expl_temp.Epoch = q0;
    cache->Plans[idx] = expl_temp;
    result = cache->Plans[idx].Plan;
  }
  return result;
}

fftw_plan d_StandaloneFFTW3Interface_getC(const fftw_iodim iodims[2],
                                          int b_sign, unsigned int flags,
                                          const emxArray_real_T *x,
                                          const emxArray_creal_T *y)
{
  fftw_plan result;
  int spec_fXAlignment;
  int spec_fYAlignment;
  c_coder_internal_fft_fftw_PlanC expl_temp;
  d_coder_internal_fft_fftw_PlanC *cache;
  const creal_T *y_data;
  const double *x_data;
  int idx;
  unsigned int q0;
  y_data = y->data;
  x_data = x->data;
  cache = c_getSingletonDoubleBoundedArra();
  if (cache->CurrentEpoch != MAX_uint32_T) {
    unsigned int qY;
    q0 = cache->CurrentEpoch;
    qY = q0 + 1U;
    if (q0 + 1U < q0) {
      qY = MAX_uint32_T;
    }
    cache->CurrentEpoch = qY;
  } else {
    cache->CurrentEpoch = 1U;
    for (idx = 0; idx < 8; idx++) {
      if (!cache->Plans[idx].Empty) {
        cache->Plans[idx].Epoch = 0U;
      }
    }
  }
  spec_fXAlignment = fftw_alignment_of((double *)&x_data[0]);
  spec_fYAlignment = fftw_alignment_of((double *)&y_data[0]);
  expl_temp.PlanSpec.fIODims.fSize[0] = 1;
  expl_temp.PlanSpec.fIODims.fSize[1] = 2;
  expl_temp.PlanSpec.fIODims.fData[2] = r;
  expl_temp.PlanSpec.fIODims.fData[3] = r;
  expl_temp.PlanSpec.fIODims.fData[0] = iodims[0];
  expl_temp.PlanSpec.fHowManyIODims.fSize[0] = 1;
  expl_temp.PlanSpec.fIODims.fData[1] = iodims[1];
  expl_temp.PlanSpec.fHowManyIODims.fSize[1] = 0;
  expl_temp.PlanSpec.fHowManyIODims.fData[0] = r;
  expl_temp.PlanSpec.fHowManyIODims.fData[1] = r;
  expl_temp.PlanSpec.fHowManyIODims.fData[2] = r;
  expl_temp.PlanSpec.fHowManyIODims.fData[3] = r;
  idx = PlanCache_findPlan(
      cache, 2, b_sign, flags, spec_fXAlignment, spec_fYAlignment, 0U,
      expl_temp.PlanSpec.fIODims.fSize, expl_temp.PlanSpec.fIODims.fData,
      expl_temp.PlanSpec.fHowManyIODims.fSize,
      expl_temp.PlanSpec.fHowManyIODims.fData);
  if (idx != 0) {
    cache->Plans[idx - 1].Epoch = cache->CurrentEpoch;
    result = cache->Plans[idx - 1].Plan;
  } else {
    fftw_plan obj_Plan;
    c_coder_internal_fft_fftw_PlanC b_expl_temp;
    fftw_iodim result_data[4];
    int lruIndex;
    lruIndex = -1;
    idx = 0;
    int exitg1;
    do {
      exitg1 = 0;
      if (idx < 8) {
        if (cache->Plans[idx].Empty) {
          exitg1 = 1;
        } else {
          if (lruIndex + 1 == 0) {
            lruIndex = idx;
          } else if (cache->Plans[idx].Epoch < cache->Plans[lruIndex].Epoch) {
            lruIndex = idx;
          }
          idx++;
        }
      } else {
        idx = lruIndex;
        exitg1 = 1;
      }
    } while (exitg1 == 0);
    b_expl_temp = cache->Plans[idx];
    if (!b_expl_temp.Empty) {
      fftw_destroy_plan(b_expl_temp.Plan);
    }
    q0 = cache->CurrentEpoch;
    result_data[0] = iodims[0];
    result_data[1] = iodims[1];
    obj_Plan = fftw_plan_guru_dft_r2c(2, &result_data[0], 0, &result_data[0],
                                      (double *)&x_data[0],
                                      (fftw_complex *)&y_data[0], flags);
    expl_temp.Empty = false;
    expl_temp.Plan = obj_Plan;
    expl_temp.PlanSpec.fRank = 2;
    expl_temp.PlanSpec.fHowManyRank = 0;
    expl_temp.PlanSpec.fSign = b_sign;
    expl_temp.PlanSpec.fFlags = flags;
    expl_temp.PlanSpec.fXAlignment = spec_fXAlignment;
    expl_temp.PlanSpec.fYAlignment = spec_fYAlignment;
    expl_temp.PlanSpec.fAlgorithm = 0U;
    expl_temp.Epoch = q0;
    cache->Plans[idx] = expl_temp;
    result = cache->Plans[idx].Plan;
  }
  return result;
}

fftw_plan e_StandaloneFFTW3Interface_getC(const fftw_iodim iodims[2],
                                          int b_sign, unsigned int flags,
                                          const emxArray_creal_T *x,
                                          const emxArray_creal_T *y)
{
  fftw_plan result;
  int spec_fXAlignment;
  int spec_fYAlignment;
  c_coder_internal_fft_fftw_PlanC expl_temp;
  d_coder_internal_fft_fftw_PlanC *cache;
  const creal_T *x_data;
  const creal_T *y_data;
  int idx;
  unsigned int q0;
  y_data = y->data;
  x_data = x->data;
  cache = c_getSingletonDoubleBoundedArra();
  if (cache->CurrentEpoch != MAX_uint32_T) {
    unsigned int qY;
    q0 = cache->CurrentEpoch;
    qY = q0 + 1U;
    if (q0 + 1U < q0) {
      qY = MAX_uint32_T;
    }
    cache->CurrentEpoch = qY;
  } else {
    cache->CurrentEpoch = 1U;
    for (idx = 0; idx < 8; idx++) {
      if (!cache->Plans[idx].Empty) {
        cache->Plans[idx].Epoch = 0U;
      }
    }
  }
  spec_fXAlignment = fftw_alignment_of((double *)&x_data[0]);
  spec_fYAlignment = fftw_alignment_of((double *)&y_data[0]);
  expl_temp.PlanSpec.fIODims.fSize[0] = 1;
  expl_temp.PlanSpec.fIODims.fSize[1] = 2;
  expl_temp.PlanSpec.fIODims.fData[2] = r;
  expl_temp.PlanSpec.fIODims.fData[3] = r;
  expl_temp.PlanSpec.fIODims.fData[0] = iodims[0];
  expl_temp.PlanSpec.fHowManyIODims.fSize[0] = 1;
  expl_temp.PlanSpec.fIODims.fData[1] = iodims[1];
  expl_temp.PlanSpec.fHowManyIODims.fSize[1] = 0;
  expl_temp.PlanSpec.fHowManyIODims.fData[0] = r;
  expl_temp.PlanSpec.fHowManyIODims.fData[1] = r;
  expl_temp.PlanSpec.fHowManyIODims.fData[2] = r;
  expl_temp.PlanSpec.fHowManyIODims.fData[3] = r;
  idx = PlanCache_findPlan(
      cache, 2, b_sign, flags, spec_fXAlignment, spec_fYAlignment, 1U,
      expl_temp.PlanSpec.fIODims.fSize, expl_temp.PlanSpec.fIODims.fData,
      expl_temp.PlanSpec.fHowManyIODims.fSize,
      expl_temp.PlanSpec.fHowManyIODims.fData);
  if (idx != 0) {
    cache->Plans[idx - 1].Epoch = cache->CurrentEpoch;
    result = cache->Plans[idx - 1].Plan;
  } else {
    fftw_plan obj_Plan;
    c_coder_internal_fft_fftw_PlanC b_expl_temp;
    fftw_iodim result_data[4];
    int lruIndex;
    lruIndex = -1;
    idx = 0;
    int exitg1;
    do {
      exitg1 = 0;
      if (idx < 8) {
        if (cache->Plans[idx].Empty) {
          exitg1 = 1;
        } else {
          if (lruIndex + 1 == 0) {
            lruIndex = idx;
          } else if (cache->Plans[idx].Epoch < cache->Plans[lruIndex].Epoch) {
            lruIndex = idx;
          }
          idx++;
        }
      } else {
        idx = lruIndex;
        exitg1 = 1;
      }
    } while (exitg1 == 0);
    b_expl_temp = cache->Plans[idx];
    if (!b_expl_temp.Empty) {
      fftw_destroy_plan(b_expl_temp.Plan);
    }
    q0 = cache->CurrentEpoch;
    result_data[0] = iodims[0];
    result_data[1] = iodims[1];
    obj_Plan = fftw_plan_guru_dft(2, &result_data[0], 0, &result_data[0],
                                  (fftw_complex *)&x_data[0],
                                  (fftw_complex *)&y_data[0], b_sign, flags);
    expl_temp.Empty = false;
    expl_temp.Plan = obj_Plan;
    expl_temp.PlanSpec.fRank = 2;
    expl_temp.PlanSpec.fHowManyRank = 0;
    expl_temp.PlanSpec.fSign = b_sign;
    expl_temp.PlanSpec.fFlags = flags;
    expl_temp.PlanSpec.fXAlignment = spec_fXAlignment;
    expl_temp.PlanSpec.fYAlignment = spec_fYAlignment;
    expl_temp.PlanSpec.fAlgorithm = 1U;
    expl_temp.Epoch = q0;
    cache->Plans[idx] = expl_temp;
    result = cache->Plans[idx].Plan;
  }
  return result;
}

fftwf_plan f_StandaloneFFTW3Interface_getC(const fftwf_iodim iodims[3],
                                           int b_sign, unsigned int flags,
                                           const emxArray_real32_T *x,
                                           const emxArray_creal32_T *y)
{
  fftwf_plan result;
  int spec_fXAlignment;
  int spec_fYAlignment;
  e_coder_internal_fft_fftw_PlanC expl_temp;
  f_coder_internal_fft_fftw_PlanC *cache;
  const creal32_T *y_data;
  const float *x_data;
  int idx;
  unsigned int q0;
  y_data = y->data;
  x_data = x->data;
  cache = c_getSingletonSingleBoundedArra();
  if (cache->CurrentEpoch != MAX_uint32_T) {
    unsigned int qY;
    q0 = cache->CurrentEpoch;
    qY = q0 + 1U;
    if (q0 + 1U < q0) {
      qY = MAX_uint32_T;
    }
    cache->CurrentEpoch = qY;
  } else {
    cache->CurrentEpoch = 1U;
    for (idx = 0; idx < 8; idx++) {
      if (!cache->Plans[idx].Empty) {
        cache->Plans[idx].Epoch = 0U;
      }
    }
  }
  spec_fXAlignment = fftwf_alignment_of((float *)&x_data[0]);
  spec_fYAlignment = fftwf_alignment_of((float *)&y_data[0]);
  expl_temp.PlanSpec.fIODims.fSize[0] = 1;
  expl_temp.PlanSpec.fIODims.fSize[1] = 3;
  expl_temp.PlanSpec.fIODims.fData[3] = r1;
  expl_temp.PlanSpec.fIODims.fData[0] = iodims[0];
  expl_temp.PlanSpec.fIODims.fData[1] = iodims[1];
  expl_temp.PlanSpec.fIODims.fData[2] = iodims[2];
  expl_temp.PlanSpec.fHowManyIODims.fSize[0] = 1;
  expl_temp.PlanSpec.fHowManyIODims.fSize[1] = 0;
  expl_temp.PlanSpec.fHowManyIODims.fData[0] = r1;
  expl_temp.PlanSpec.fHowManyIODims.fData[1] = r1;
  expl_temp.PlanSpec.fHowManyIODims.fData[2] = r1;
  expl_temp.PlanSpec.fHowManyIODims.fData[3] = r1;
  idx = b_PlanCache_findPlan(
      cache, b_sign, flags, spec_fXAlignment, spec_fYAlignment, 0U,
      expl_temp.PlanSpec.fIODims.fSize, expl_temp.PlanSpec.fIODims.fData,
      expl_temp.PlanSpec.fHowManyIODims.fSize,
      expl_temp.PlanSpec.fHowManyIODims.fData);
  if (idx != 0) {
    cache->Plans[idx - 1].Epoch = cache->CurrentEpoch;
    result = cache->Plans[idx - 1].Plan;
  } else {
    fftwf_plan obj_Plan;
    e_coder_internal_fft_fftw_PlanC b_expl_temp;
    fftwf_iodim result_data[4];
    int lruIndex;
    lruIndex = -1;
    idx = 0;
    int exitg1;
    do {
      exitg1 = 0;
      if (idx < 8) {
        if (cache->Plans[idx].Empty) {
          exitg1 = 1;
        } else {
          if (lruIndex + 1 == 0) {
            lruIndex = idx;
          } else if (cache->Plans[idx].Epoch < cache->Plans[lruIndex].Epoch) {
            lruIndex = idx;
          }
          idx++;
        }
      } else {
        idx = lruIndex;
        exitg1 = 1;
      }
    } while (exitg1 == 0);
    b_expl_temp = cache->Plans[idx];
    if (!b_expl_temp.Empty) {
      fftwf_destroy_plan(b_expl_temp.Plan);
    }
    q0 = cache->CurrentEpoch;
    result_data[0] = iodims[0];
    result_data[1] = iodims[1];
    result_data[2] = iodims[2];
    obj_Plan = fftwf_plan_guru_dft_r2c(3, &result_data[0], 0, &result_data[0],
                                       (float *)&x_data[0],
                                       (fftwf_complex *)&y_data[0], flags);
    expl_temp.Empty = false;
    expl_temp.Plan = obj_Plan;
    expl_temp.PlanSpec.fRank = 3;
    expl_temp.PlanSpec.fHowManyRank = 0;
    expl_temp.PlanSpec.fSign = b_sign;
    expl_temp.PlanSpec.fFlags = flags;
    expl_temp.PlanSpec.fXAlignment = spec_fXAlignment;
    expl_temp.PlanSpec.fYAlignment = spec_fYAlignment;
    expl_temp.PlanSpec.fAlgorithm = 0U;
    expl_temp.Epoch = q0;
    cache->Plans[idx] = expl_temp;
    result = cache->Plans[idx].Plan;
  }
  return result;
}

fftwf_plan g_StandaloneFFTW3Interface_getC(const fftwf_iodim iodims[3],
                                           int b_sign, unsigned int flags,
                                           const emxArray_creal32_T *x,
                                           const emxArray_creal32_T *y)
{
  fftwf_plan result;
  int spec_fXAlignment;
  int spec_fYAlignment;
  e_coder_internal_fft_fftw_PlanC expl_temp;
  f_coder_internal_fft_fftw_PlanC *cache;
  const creal32_T *x_data;
  const creal32_T *y_data;
  int idx;
  unsigned int q0;
  y_data = y->data;
  x_data = x->data;
  cache = c_getSingletonSingleBoundedArra();
  if (cache->CurrentEpoch != MAX_uint32_T) {
    unsigned int qY;
    q0 = cache->CurrentEpoch;
    qY = q0 + 1U;
    if (q0 + 1U < q0) {
      qY = MAX_uint32_T;
    }
    cache->CurrentEpoch = qY;
  } else {
    cache->CurrentEpoch = 1U;
    for (idx = 0; idx < 8; idx++) {
      if (!cache->Plans[idx].Empty) {
        cache->Plans[idx].Epoch = 0U;
      }
    }
  }
  spec_fXAlignment = fftwf_alignment_of((float *)&x_data[0]);
  spec_fYAlignment = fftwf_alignment_of((float *)&y_data[0]);
  expl_temp.PlanSpec.fIODims.fSize[0] = 1;
  expl_temp.PlanSpec.fIODims.fSize[1] = 3;
  expl_temp.PlanSpec.fIODims.fData[3] = r1;
  expl_temp.PlanSpec.fIODims.fData[0] = iodims[0];
  expl_temp.PlanSpec.fIODims.fData[1] = iodims[1];
  expl_temp.PlanSpec.fIODims.fData[2] = iodims[2];
  expl_temp.PlanSpec.fHowManyIODims.fSize[0] = 1;
  expl_temp.PlanSpec.fHowManyIODims.fSize[1] = 0;
  expl_temp.PlanSpec.fHowManyIODims.fData[0] = r1;
  expl_temp.PlanSpec.fHowManyIODims.fData[1] = r1;
  expl_temp.PlanSpec.fHowManyIODims.fData[2] = r1;
  expl_temp.PlanSpec.fHowManyIODims.fData[3] = r1;
  idx = b_PlanCache_findPlan(
      cache, b_sign, flags, spec_fXAlignment, spec_fYAlignment, 1U,
      expl_temp.PlanSpec.fIODims.fSize, expl_temp.PlanSpec.fIODims.fData,
      expl_temp.PlanSpec.fHowManyIODims.fSize,
      expl_temp.PlanSpec.fHowManyIODims.fData);
  if (idx != 0) {
    cache->Plans[idx - 1].Epoch = cache->CurrentEpoch;
    result = cache->Plans[idx - 1].Plan;
  } else {
    fftwf_plan obj_Plan;
    e_coder_internal_fft_fftw_PlanC b_expl_temp;
    fftwf_iodim result_data[4];
    int lruIndex;
    lruIndex = -1;
    idx = 0;
    int exitg1;
    do {
      exitg1 = 0;
      if (idx < 8) {
        if (cache->Plans[idx].Empty) {
          exitg1 = 1;
        } else {
          if (lruIndex + 1 == 0) {
            lruIndex = idx;
          } else if (cache->Plans[idx].Epoch < cache->Plans[lruIndex].Epoch) {
            lruIndex = idx;
          }
          idx++;
        }
      } else {
        idx = lruIndex;
        exitg1 = 1;
      }
    } while (exitg1 == 0);
    b_expl_temp = cache->Plans[idx];
    if (!b_expl_temp.Empty) {
      fftwf_destroy_plan(b_expl_temp.Plan);
    }
    q0 = cache->CurrentEpoch;
    result_data[0] = iodims[0];
    result_data[1] = iodims[1];
    result_data[2] = iodims[2];
    obj_Plan = fftwf_plan_guru_dft(3, &result_data[0], 0, &result_data[0],
                                   (fftwf_complex *)&x_data[0],
                                   (fftwf_complex *)&y_data[0], b_sign, flags);
    expl_temp.Empty = false;
    expl_temp.Plan = obj_Plan;
    expl_temp.PlanSpec.fRank = 3;
    expl_temp.PlanSpec.fHowManyRank = 0;
    expl_temp.PlanSpec.fSign = b_sign;
    expl_temp.PlanSpec.fFlags = flags;
    expl_temp.PlanSpec.fXAlignment = spec_fXAlignment;
    expl_temp.PlanSpec.fYAlignment = spec_fYAlignment;
    expl_temp.PlanSpec.fAlgorithm = 1U;
    expl_temp.Epoch = q0;
    cache->Plans[idx] = expl_temp;
    result = cache->Plans[idx].Plan;
  }
  return result;
}

/* End of code generation (StandaloneFFTW3Interface.c) */
