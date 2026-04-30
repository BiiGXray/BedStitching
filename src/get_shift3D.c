/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * get_shift3D.c
 *
 * Code generation for function 'get_shift3D'
 *
 */

/* Include files */
#include "get_shift3D.h"
#include "fftn.h"
#include "get_rotZ_data.h"
#include "get_rotZ_emxutil.h"
#include "get_rotZ_initialize.h"
#include "get_rotZ_types.h"
#include "ifftn.h"
#include "rt_nonfinite.h"
#include "tic.h"
#include "toc.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Declarations */
static void binary_expand_op_2(emxArray_creal32_T *in1,
                               const emxArray_creal32_T *in2,
                               const emxArray_real32_T *in3,
                               const emxArray_real32_T *in4);

static int div_s32(int numerator, int denominator);

static float rt_hypotf_snf(float u0, float u1);

/* Function Definitions */
static void binary_expand_op_2(emxArray_creal32_T *in1,
                               const emxArray_creal32_T *in2,
                               const emxArray_real32_T *in3,
                               const emxArray_real32_T *in4)
{
  emxArray_creal32_T *b_in1;
  const creal32_T *in2_data;
  creal32_T *b_in1_data;
  creal32_T *in1_data;
  const float *in3_data;
  const float *in4_data;
  int aux_0_2;
  int aux_1_2;
  int aux_2_2;
  int aux_3_2;
  int b_loop_ub;
  int c_loop_ub;
  int i;
  int i1;
  int i2;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_0_2;
  int stride_1_0;
  int stride_1_1;
  int stride_1_2;
  int stride_2_0;
  int stride_2_1;
  int stride_2_2;
  int stride_3_0;
  int stride_3_1;
  int stride_3_2;
  in4_data = in4->data;
  in3_data = in3->data;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_creal32_T(&b_in1);
  if (in4->size[0] == 1) {
    i = in3->size[0];
  } else {
    i = in4->size[0];
  }
  if (i == 1) {
    if (in2->size[0] == 1) {
      loop_ub = in1->size[0];
    } else {
      loop_ub = in2->size[0];
    }
  } else {
    loop_ub = i;
  }
  i = b_in1->size[0] * b_in1->size[1] * b_in1->size[2];
  b_in1->size[0] = loop_ub;
  if (in4->size[1] == 1) {
    i1 = in3->size[1];
  } else {
    i1 = in4->size[1];
  }
  if (i1 == 1) {
    if (in2->size[1] == 1) {
      b_loop_ub = in1->size[1];
    } else {
      b_loop_ub = in2->size[1];
    }
  } else {
    b_loop_ub = i1;
  }
  b_in1->size[1] = b_loop_ub;
  if (in4->size[2] == 1) {
    i1 = in3->size[2];
  } else {
    i1 = in4->size[2];
  }
  if (i1 == 1) {
    if (in2->size[2] == 1) {
      c_loop_ub = in1->size[2];
    } else {
      c_loop_ub = in2->size[2];
    }
  } else {
    c_loop_ub = i1;
  }
  b_in1->size[2] = c_loop_ub;
  emxEnsureCapacity_creal32_T(b_in1, i);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_0_2 = (in1->size[2] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_1_1 = (in2->size[1] != 1);
  stride_1_2 = (in2->size[2] != 1);
  stride_2_0 = (in3->size[0] != 1);
  stride_2_1 = (in3->size[1] != 1);
  stride_2_2 = (in3->size[2] != 1);
  stride_3_0 = (in4->size[0] != 1);
  stride_3_1 = (in4->size[1] != 1);
  stride_3_2 = (in4->size[2] != 1);
  aux_0_2 = 0;
  aux_1_2 = 0;
  aux_2_2 = 0;
  aux_3_2 = 0;
  for (i = 0; i < c_loop_ub; i++) {
    int aux_0_1;
    int aux_1_1;
    int aux_2_1;
    int aux_3_1;
    aux_0_1 = 0;
    aux_1_1 = 0;
    aux_2_1 = 0;
    aux_3_1 = 0;
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      for (i2 = 0; i2 < loop_ub; i2++) {
        float b_in1_re_tmp;
        float c_in1_re_tmp;
        float in1_im;
        float in1_re;
        float in1_re_tmp;
        int b_in1_re_tmp_tmp;
        int in1_re_tmp_tmp;
        in1_re_tmp_tmp = i2 * stride_0_0;
        in1_im = in1_data[(in1_re_tmp_tmp + in1->size[0] * aux_0_1) +
                          in1->size[0] * in1->size[1] * aux_0_2]
                     .re;
        b_in1_re_tmp_tmp = i2 * stride_1_0;
        in1_re_tmp = in2_data[(b_in1_re_tmp_tmp + in2->size[0] * aux_1_1) +
                              in2->size[0] * in2->size[1] * aux_1_2]
                         .im;
        b_in1_re_tmp = in1_data[(in1_re_tmp_tmp + in1->size[0] * aux_0_1) +
                                in1->size[0] * in1->size[1] * aux_0_2]
                           .im;
        c_in1_re_tmp = in2_data[(b_in1_re_tmp_tmp + in2->size[0] * aux_1_1) +
                                in2->size[0] * in2->size[1] * aux_1_2]
                           .re;
        in1_re = in1_im * c_in1_re_tmp - b_in1_re_tmp * in1_re_tmp;
        in1_im = in1_im * in1_re_tmp + b_in1_re_tmp * c_in1_re_tmp;
        in1_re_tmp = in3_data[(i2 * stride_2_0 + in3->size[0] * aux_2_1) +
                              in3->size[0] * in3->size[1] * aux_2_2] *
                     in4_data[(i2 * stride_3_0 + in4->size[0] * aux_3_1) +
                              in4->size[0] * in4->size[1] * aux_3_2];
        if (in1_im == 0.0F) {
          b_in1_data[(i2 + b_in1->size[0] * i1) +
                     b_in1->size[0] * b_in1->size[1] * i]
              .re = in1_re / in1_re_tmp;
          b_in1_data[(i2 + b_in1->size[0] * i1) +
                     b_in1->size[0] * b_in1->size[1] * i]
              .im = 0.0F;
        } else if (in1_re == 0.0F) {
          b_in1_data[(i2 + b_in1->size[0] * i1) +
                     b_in1->size[0] * b_in1->size[1] * i]
              .re = 0.0F;
          b_in1_data[(i2 + b_in1->size[0] * i1) +
                     b_in1->size[0] * b_in1->size[1] * i]
              .im = in1_im / in1_re_tmp;
        } else {
          b_in1_data[(i2 + b_in1->size[0] * i1) +
                     b_in1->size[0] * b_in1->size[1] * i]
              .re = in1_re / in1_re_tmp;
          b_in1_data[(i2 + b_in1->size[0] * i1) +
                     b_in1->size[0] * b_in1->size[1] * i]
              .im = in1_im / in1_re_tmp;
        }
      }
      aux_3_1 += stride_3_1;
      aux_2_1 += stride_2_1;
      aux_1_1 += stride_1_1;
      aux_0_1 += stride_0_1;
    }
    aux_3_2 += stride_3_2;
    aux_2_2 += stride_2_2;
    aux_1_2 += stride_1_2;
    aux_0_2 += stride_0_2;
  }
  ifftn(b_in1, in1);
  emxFree_creal32_T(&b_in1);
}

static int div_s32(int numerator, int denominator)
{
  int quotient;
  if (denominator == 0) {
    if (numerator >= 0) {
      quotient = MAX_int32_T;
    } else {
      quotient = MIN_int32_T;
    }
  } else {
    unsigned int tempAbsQuotient;
    unsigned int u;
    if (numerator < 0) {
      tempAbsQuotient = ~(unsigned int)numerator + 1U;
    } else {
      tempAbsQuotient = (unsigned int)numerator;
    }
    if (denominator < 0) {
      u = ~(unsigned int)denominator + 1U;
    } else {
      u = (unsigned int)denominator;
    }
    tempAbsQuotient /= u;
    if ((numerator < 0) != (denominator < 0)) {
      quotient = -(int)tempAbsQuotient;
    } else {
      quotient = (int)tempAbsQuotient;
    }
  }
  return quotient;
}

static float rt_hypotf_snf(float u0, float u1)
{
  float a;
  float b;
  float y;
  a = fabsf(u0);
  b = fabsf(u1);
  if (a < b) {
    a /= b;
    y = b * sqrtf(a * a + 1.0F);
  } else if (a > b) {
    b /= a;
    y = a * sqrtf(b * b + 1.0F);
  } else if (rtIsNaNF(b)) {
    y = rtNaNF;
  } else {
    y = a * 1.41421354F;
  }
  return y;
}

void get_shift3D(const emxArray_real32_T *vol,
                 const emxArray_real32_T *template, double shiftcoord[3])
{
  emxArray_creal32_T *b_ftvol;
  emxArray_creal32_T *fttemp;
  emxArray_creal32_T *ftvol;
  emxArray_real32_T *Epc;
  emxArray_real32_T *b_r;
  creal32_T *b_ftvol_data;
  creal32_T *fttemp_data;
  creal32_T *ftvol_data;
  float xtmp_im;
  float xtmp_re;
  float *Epc_data;
  float *b_r1;
  int b_k;
  int dim;
  int i;
  int ic;
  int j;
  int k;
  int lowerDim;
  int midoffset;
  int npages;
  int vlend2;
  int vspread;
  int vstride;
  int xtmp_re_tmp_tmp;
  if (!isInitialized_get_rotZ) {
    get_rotZ_initialize();
  }
  /*  Author: dsanderson */
  tic();
  emxInit_creal32_T(&ftvol);
  b_fftn(vol, ftvol);
  ftvol_data = ftvol->data;
  emxInit_creal32_T(&fttemp);
  b_fftn(template, fttemp);
  fttemp_data = fttemp->data;
  ic = fttemp->size[0] * fttemp->size[1] * fttemp->size[2];
  for (xtmp_re_tmp_tmp = 0; xtmp_re_tmp_tmp < ic; xtmp_re_tmp_tmp++) {
    fttemp_data[xtmp_re_tmp_tmp].im = -fttemp_data[xtmp_re_tmp_tmp].im;
  }
  /*  Edit to dsanderson code: further robustness to intensity differences */
  /*  between the image is achived using the normalized phase correlation */
  /*  due to f_x_pol_rot_2D can be zero --> */
  /*  abs(F1.*conj(F1)) != abs(F1).*abs(conj(F1)) */
  lowerDim = ftvol->size[0] * ftvol->size[1] * ftvol->size[2];
  emxInit_real32_T(&Epc, 3);
  xtmp_re_tmp_tmp = Epc->size[0] * Epc->size[1] * Epc->size[2];
  Epc->size[0] = ftvol->size[0];
  Epc->size[1] = ftvol->size[1];
  Epc->size[2] = ftvol->size[2];
  emxEnsureCapacity_real32_T(Epc, xtmp_re_tmp_tmp);
  Epc_data = Epc->data;
  for (k = 0; k < lowerDim; k++) {
    Epc_data[k] = rt_hypotf_snf(ftvol_data[k].re, ftvol_data[k].im);
  }
  emxInit_real32_T(&b_r, 3);
  xtmp_re_tmp_tmp = b_r->size[0] * b_r->size[1] * b_r->size[2];
  b_r->size[0] = fttemp->size[0];
  b_r->size[1] = fttemp->size[1];
  b_r->size[2] = fttemp->size[2];
  emxEnsureCapacity_real32_T(b_r, xtmp_re_tmp_tmp);
  b_r1 = b_r->data;
  for (k = 0; k < ic; k++) {
    b_r1[k] = rt_hypotf_snf(fttemp_data[k].re, fttemp_data[k].im);
  }
  if (ftvol->size[0] == 1) {
    ic = fttemp->size[0];
  } else {
    ic = ftvol->size[0];
  }
  if (Epc->size[0] == 1) {
    vlend2 = b_r->size[0];
  } else {
    vlend2 = Epc->size[0];
  }
  if (ftvol->size[1] == 1) {
    vstride = fttemp->size[1];
  } else {
    vstride = ftvol->size[1];
  }
  if (Epc->size[1] == 1) {
    npages = b_r->size[1];
  } else {
    npages = Epc->size[1];
  }
  if (ftvol->size[2] == 1) {
    vspread = fttemp->size[2];
  } else {
    vspread = ftvol->size[2];
  }
  if (Epc->size[2] == 1) {
    midoffset = b_r->size[2];
  } else {
    midoffset = Epc->size[2];
  }
  if ((ftvol->size[0] == fttemp->size[0]) &&
      (ftvol->size[1] == fttemp->size[1]) &&
      (ftvol->size[2] == fttemp->size[2]) && (Epc->size[0] == b_r->size[0]) &&
      (Epc->size[1] == b_r->size[1]) && (Epc->size[2] == b_r->size[2]) &&
      (ic == vlend2) && (vstride == npages) && (vspread == midoffset)) {
    emxInit_creal32_T(&b_ftvol);
    xtmp_re_tmp_tmp = b_ftvol->size[0] * b_ftvol->size[1] * b_ftvol->size[2];
    b_ftvol->size[0] = ftvol->size[0];
    b_ftvol->size[1] = ftvol->size[1];
    b_ftvol->size[2] = ftvol->size[2];
    emxEnsureCapacity_creal32_T(b_ftvol, xtmp_re_tmp_tmp);
    b_ftvol_data = b_ftvol->data;
    for (xtmp_re_tmp_tmp = 0; xtmp_re_tmp_tmp < lowerDim; xtmp_re_tmp_tmp++) {
      float b_ftvol_re_tmp;
      float ftvol_re;
      float ftvol_re_tmp;
      xtmp_re = ftvol_data[xtmp_re_tmp_tmp].re;
      xtmp_im = fttemp_data[xtmp_re_tmp_tmp].im;
      ftvol_re_tmp = ftvol_data[xtmp_re_tmp_tmp].im;
      b_ftvol_re_tmp = fttemp_data[xtmp_re_tmp_tmp].re;
      ftvol_re = xtmp_re * b_ftvol_re_tmp - ftvol_re_tmp * xtmp_im;
      xtmp_re = xtmp_re * xtmp_im + ftvol_re_tmp * b_ftvol_re_tmp;
      xtmp_im = Epc_data[xtmp_re_tmp_tmp] * b_r1[xtmp_re_tmp_tmp];
      if (xtmp_re == 0.0F) {
        b_ftvol_data[xtmp_re_tmp_tmp].re = ftvol_re / xtmp_im;
        b_ftvol_data[xtmp_re_tmp_tmp].im = 0.0F;
      } else if (ftvol_re == 0.0F) {
        b_ftvol_data[xtmp_re_tmp_tmp].re = 0.0F;
        b_ftvol_data[xtmp_re_tmp_tmp].im = xtmp_re / xtmp_im;
      } else {
        b_ftvol_data[xtmp_re_tmp_tmp].re = ftvol_re / xtmp_im;
        b_ftvol_data[xtmp_re_tmp_tmp].im = xtmp_re / xtmp_im;
      }
    }
    ifftn(b_ftvol, ftvol);
    ftvol_data = ftvol->data;
    emxFree_creal32_T(&b_ftvol);
  } else {
    binary_expand_op_2(ftvol, fttemp, Epc, b_r);
    ftvol_data = ftvol->data;
  }
  emxFree_real32_T(&b_r);
  emxFree_creal32_T(&fttemp);
  k = 3;
  if (ftvol->size[2] == 1) {
    k = 2;
  }
  for (dim = 0; dim < k; dim++) {
    b_k = 3;
    if (ftvol->size[2] == 1) {
      b_k = 2;
    }
    if ((dim + 1 <= b_k) && (ftvol->size[dim] > 1)) {
      vlend2 = (int)((unsigned int)ftvol->size[dim] >> 1);
      vstride = 1;
      for (b_k = 0; b_k < dim; b_k++) {
        vstride *= ftvol->size[b_k];
      }
      npages = 1;
      lowerDim = dim + 2;
      for (b_k = lowerDim; b_k < 4; b_k++) {
        npages *= ftvol->size[b_k - 1];
      }
      vspread = (ftvol->size[dim] - 1) * vstride;
      midoffset = vlend2 * vstride - 1;
      if (vlend2 << 1 == ftvol->size[dim]) {
        int i2;
        i2 = 0;
        for (i = 0; i < npages; i++) {
          int i1;
          i1 = i2;
          i2 += vspread;
          for (j = 0; j < vstride; j++) {
            int ib;
            i1++;
            i2++;
            ib = i1 + midoffset;
            for (b_k = 0; b_k < vlend2; b_k++) {
              xtmp_re_tmp_tmp = b_k * vstride;
              lowerDim = (i1 + xtmp_re_tmp_tmp) - 1;
              xtmp_re = ftvol_data[lowerDim].re;
              xtmp_im = ftvol_data[lowerDim].im;
              ftvol_data[lowerDim] = ftvol_data[ib + xtmp_re_tmp_tmp];
              xtmp_re_tmp_tmp = ib + b_k * vstride;
              ftvol_data[xtmp_re_tmp_tmp].re = xtmp_re;
              ftvol_data[xtmp_re_tmp_tmp].im = xtmp_im;
            }
          }
        }
      } else {
        int i2;
        i2 = 0;
        for (i = 0; i < npages; i++) {
          int i1;
          i1 = i2;
          i2 += vspread;
          for (j = 0; j < vstride; j++) {
            int ib;
            i1++;
            i2++;
            ib = i1 + midoffset;
            xtmp_re = ftvol_data[ib].re;
            xtmp_im = ftvol_data[ib].im;
            for (b_k = 0; b_k < vlend2; b_k++) {
              ic = ib + vstride;
              xtmp_re_tmp_tmp = (i1 + b_k * vstride) - 1;
              ftvol_data[ib] = ftvol_data[xtmp_re_tmp_tmp];
              ftvol_data[xtmp_re_tmp_tmp] = ftvol_data[ic];
              ib = ic;
            }
            ftvol_data[ib].re = xtmp_re;
            ftvol_data[ib].im = xtmp_im;
          }
        }
      }
    }
  }
  xtmp_re_tmp_tmp = Epc->size[0] * Epc->size[1] * Epc->size[2];
  Epc->size[0] = ftvol->size[0];
  Epc->size[1] = ftvol->size[1];
  Epc->size[2] = ftvol->size[2];
  emxEnsureCapacity_real32_T(Epc, xtmp_re_tmp_tmp);
  Epc_data = Epc->data;
  vspread = ftvol->size[0] * ftvol->size[1];
  ic = vspread * ftvol->size[2];
  for (xtmp_re_tmp_tmp = 0; xtmp_re_tmp_tmp < ic; xtmp_re_tmp_tmp++) {
    Epc_data[xtmp_re_tmp_tmp] = ftvol_data[xtmp_re_tmp_tmp].re;
  }
  emxFree_creal32_T(&ftvol);
  lowerDim = Epc->size[0] * (Epc->size[1] * Epc->size[2]) - 1;
  for (i = 0; i <= lowerDim; i++) {
    if (rtIsNaNF(Epc_data[i])) {
      Epc_data[i] = 0.0F;
    }
  }
  if (ic <= 2) {
    if (ic == 1) {
      lowerDim = 1;
    } else {
      xtmp_im = Epc_data[ic - 1];
      if ((Epc_data[0] < xtmp_im) ||
          (rtIsNaNF(Epc_data[0]) && (!rtIsNaNF(xtmp_im)))) {
        lowerDim = ic;
      } else {
        lowerDim = 1;
      }
    }
  } else {
    if (!rtIsNaNF(Epc_data[0])) {
      lowerDim = 1;
    } else {
      bool exitg1;
      lowerDim = 0;
      k = 2;
      exitg1 = false;
      while ((!exitg1) && (k <= ic)) {
        if (!rtIsNaNF(Epc_data[k - 1])) {
          lowerDim = k;
          exitg1 = true;
        } else {
          k++;
        }
      }
    }
    if (lowerDim == 0) {
      lowerDim = 1;
    } else {
      xtmp_re = Epc_data[lowerDim - 1];
      xtmp_re_tmp_tmp = lowerDim + 1;
      for (k = xtmp_re_tmp_tmp; k <= ic; k++) {
        xtmp_im = Epc_data[k - 1];
        if (xtmp_re < xtmp_im) {
          xtmp_re = xtmp_im;
          lowerDim = k;
        }
      }
    }
  }
  ic = div_s32(lowerDim - 1, vspread);
  xtmp_re_tmp_tmp = ic + 1;
  lowerDim -= ic * vspread;
  ic = div_s32(lowerDim - 1, Epc->size[0]);
  lowerDim -= ic * Epc->size[0];
  emxFree_real32_T(&Epc);
  shiftcoord[0] = ceil(((double)vol->size[0] / 2.0 + 1.0) - (double)lowerDim);
  shiftcoord[1] = ceil(((double)vol->size[1] / 2.0 + 1.0) - (double)(ic + 1));
  shiftcoord[2] =
      ceil(((double)vol->size[2] / 2.0 + 1.0) - (double)xtmp_re_tmp_tmp);
  /* dsanderson, ceil added. */
  /*  memory().MemUsedMATLAB / 1048576; */
  toc();
  /*  Edit to dsanderson code: initial overlap is no longer added, and */
  /*  instead the number given is the shift in the z direction as it is */
  /*  given the shifts in x and y. */
  /*      shiftcoord(3)=shiftcoord(3)+overlap; */
}

/* End of code generation (get_shift3D.c) */
