/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ifftn.c
 *
 * Code generation for function 'ifftn'
 *
 */

/* Include files */
#include "ifftn.h"
#include "StandaloneFFTW3Interface.h"
#include "get_rotZ_data.h"
#include "get_rotZ_emxutil.h"
#include "get_rotZ_types.h"
#include "rt_nonfinite.h"
#include "fftw3.h"

/* Function Definitions */
void ifftn(const emxArray_creal32_T *x, emxArray_creal32_T *y)
{
  cell_wrap_0 b_index[3];
  emxArray_creal32_T *b_x;
  emxArray_creal32_T *xPadded;
  emxArray_int32_T *b_r;
  emxArray_int32_T *b_r1;
  emxArray_int32_T *r2;
  emxArray_int32_T *r3;
  emxArray_int32_T *r4;
  emxArray_int32_T *r5;
  const creal32_T *x_data;
  creal32_T *y_data;
  int lens[3];
  int ySize[3];
  int dimsIndex;
  int i;
  int k;
  bool guard1;
  x_data = x->data;
  lens[0] = x->size[0];
  lens[1] = x->size[1];
  lens[2] = x->size[2];
  emxInitMatrix_cell_wrap_0(b_index);
  emxInit_creal32_T(&xPadded);
  emxInit_int32_T(&b_r, 1);
  emxInit_int32_T(&b_r1, 1);
  emxInit_int32_T(&r2, 1);
  emxInit_int32_T(&r3, 1);
  emxInit_int32_T(&r4, 1);
  emxInit_int32_T(&r5, 1);
  emxInit_creal32_T(&b_x);
  guard1 = false;
  if ((x->size[0] == 0) || (x->size[1] == 0) || (x->size[2] == 0)) {
    guard1 = true;
  } else {
    bool c_x;
    bool exitg1;
    c_x = false;
    k = 0;
    exitg1 = false;
    while ((!exitg1) && (k < 3)) {
      if (lens[k] == 0) {
        c_x = true;
        exitg1 = true;
      } else {
        k++;
      }
    }
    if (c_x) {
      guard1 = true;
    } else {
      int b_sign;
      fftwf_iodim iodims[3];
      double b_y;
      int accInStride;
      int accOutStride;
      ySize[0] = x->size[0];
      ySize[1] = x->size[1];
      ySize[2] = x->size[2];
      b_sign = FFTW_BACKWARD;
      iodims[0].n = 0;
      iodims[0].is = 0;
      iodims[0].os = 0;
      iodims[1].n = 0;
      iodims[1].is = 0;
      iodims[1].os = 0;
      iodims[2].n = 0;
      iodims[2].is = 0;
      iodims[2].os = 0;
      dimsIndex = 0;
      accInStride = 1;
      accOutStride = 1;
      for (i = 0; i < 3; i++) {
        c_x = false;
        k = 0;
        exitg1 = false;
        while ((!exitg1) && (k < 3)) {
          if (i == k) {
            c_x = true;
            exitg1 = true;
          } else {
            k++;
          }
        }
        if (c_x) {
          iodims[dimsIndex].n = ySize[i];
          iodims[dimsIndex].is = accInStride;
          iodims[dimsIndex].os = accOutStride;
          dimsIndex++;
        } else {
          /* A check that is always false is detected at compile-time.
           * Eliminating code that follows. */
        }
        accInStride *= x->size[i];
        accOutStride *= ySize[i];
      }
      fftwf_plan plan;
      dimsIndex = y->size[0] * y->size[1] * y->size[2];
      y->size[0] = x->size[0];
      y->size[1] = x->size[1];
      y->size[2] = x->size[2];
      emxEnsureCapacity_creal32_T(y, dimsIndex);
      y_data = y->data;
      plan = g_StandaloneFFTW3Interface_getC(iodims, b_sign,
                                             (unsigned int)FFTW_PRESERVE_INPUT |
                                                 (unsigned int)FFTW_ESTIMATE,
                                             x, y);
      fftwf_execute_dft(plan, (fftwf_complex *)&x_data[0],
                        (fftwf_complex *)&y_data[0]);
      b_y = (double)x->size[0] * (double)x->size[1] * (double)x->size[2];
      k = y->size[0] * y->size[1] * y->size[2];
      for (dimsIndex = 0; dimsIndex < k; dimsIndex++) {
        float ai;
        float im;
        float re;
        im = y_data[dimsIndex].re;
        ai = y_data[dimsIndex].im;
        if (ai == 0.0F) {
          re = im / (float)b_y;
          im = 0.0F;
        } else if (im == 0.0F) {
          re = 0.0F;
          im = ai / (float)b_y;
        } else {
          re = im / (float)b_y;
          im = ai / (float)b_y;
        }
        y_data[dimsIndex].re = re;
        y_data[dimsIndex].im = im;
      }
    }
  }
  if (guard1) {
    dimsIndex = y->size[0] * y->size[1] * y->size[2];
    y->size[0] = x->size[0];
    y->size[1] = x->size[1];
    y->size[2] = x->size[2];
    emxEnsureCapacity_creal32_T(y, dimsIndex);
    y_data = y->data;
    k = x->size[0] * x->size[1] * x->size[2];
    for (dimsIndex = 0; dimsIndex < k; dimsIndex++) {
      y_data[dimsIndex].re = 0.0F;
      y_data[dimsIndex].im = 0.0F;
    }
  }
  emxFree_creal32_T(&b_x);
  emxFree_int32_T(&r5);
  emxFree_int32_T(&r4);
  emxFree_int32_T(&r3);
  emxFree_int32_T(&r2);
  emxFree_int32_T(&b_r1);
  emxFree_int32_T(&b_r);
  emxFree_creal32_T(&xPadded);
  emxFreeMatrix_cell_wrap_0(b_index);
}

/* End of code generation (ifftn.c) */
