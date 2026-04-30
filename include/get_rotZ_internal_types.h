/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * get_rotZ_internal_types.h
 *
 * Code generation for function 'get_rotZ'
 *
 */

#ifndef GET_ROTZ_INTERNAL_TYPES_H
#define GET_ROTZ_INTERNAL_TYPES_H

/* Include files */
#include "get_rotZ_types.h"
#include "rtwtypes.h"
#include "fftw3.h"

/* Type Definitions */
#ifndef typedef_coder_internal_BoundedArray
#define typedef_coder_internal_BoundedArray
typedef struct {
  int fSize[2];
  fftw_iodim fData[4];
} coder_internal_BoundedArray;
#endif /* typedef_coder_internal_BoundedArray */

#ifndef typedef_c_coder_internal_fft_fftw_PlanS
#define typedef_c_coder_internal_fft_fftw_PlanS
typedef struct {
  int fRank;
  int fHowManyRank;
  int fSign;
  unsigned int fFlags;
  int fXAlignment;
  int fYAlignment;
  unsigned char fAlgorithm;
  coder_internal_BoundedArray fIODims;
  coder_internal_BoundedArray fHowManyIODims;
} c_coder_internal_fft_fftw_PlanS;
#endif /* typedef_c_coder_internal_fft_fftw_PlanS */

#ifndef typedef_c_coder_internal_fft_fftw_PlanC
#define typedef_c_coder_internal_fft_fftw_PlanC
typedef struct {
  bool Empty;
  fftw_plan Plan;
  c_coder_internal_fft_fftw_PlanS PlanSpec;
  unsigned int Epoch;
} c_coder_internal_fft_fftw_PlanC;
#endif /* typedef_c_coder_internal_fft_fftw_PlanC */

#ifndef typedef_d_coder_internal_fft_fftw_PlanC
#define typedef_d_coder_internal_fft_fftw_PlanC
typedef struct {
  c_coder_internal_fft_fftw_PlanC Plans[8];
  unsigned int CurrentEpoch;
} d_coder_internal_fft_fftw_PlanC;
#endif /* typedef_d_coder_internal_fft_fftw_PlanC */

#ifndef typedef_b_coder_internal_BoundedArray
#define typedef_b_coder_internal_BoundedArray
typedef struct {
  int fSize[2];
  fftwf_iodim fData[4];
} b_coder_internal_BoundedArray;
#endif /* typedef_b_coder_internal_BoundedArray */

#ifndef typedef_d_coder_internal_fft_fftw_PlanS
#define typedef_d_coder_internal_fft_fftw_PlanS
typedef struct {
  int fRank;
  int fHowManyRank;
  int fSign;
  unsigned int fFlags;
  int fXAlignment;
  int fYAlignment;
  unsigned char fAlgorithm;
  b_coder_internal_BoundedArray fIODims;
  b_coder_internal_BoundedArray fHowManyIODims;
} d_coder_internal_fft_fftw_PlanS;
#endif /* typedef_d_coder_internal_fft_fftw_PlanS */

#ifndef typedef_e_coder_internal_fft_fftw_PlanC
#define typedef_e_coder_internal_fft_fftw_PlanC
typedef struct {
  bool Empty;
  fftwf_plan Plan;
  d_coder_internal_fft_fftw_PlanS PlanSpec;
  unsigned int Epoch;
} e_coder_internal_fft_fftw_PlanC;
#endif /* typedef_e_coder_internal_fft_fftw_PlanC */

#ifndef typedef_f_coder_internal_fft_fftw_PlanC
#define typedef_f_coder_internal_fft_fftw_PlanC
typedef struct {
  e_coder_internal_fft_fftw_PlanC Plans[8];
  unsigned int CurrentEpoch;
} f_coder_internal_fft_fftw_PlanC;
#endif /* typedef_f_coder_internal_fft_fftw_PlanC */

#endif
/* End of code generation (get_rotZ_internal_types.h) */
