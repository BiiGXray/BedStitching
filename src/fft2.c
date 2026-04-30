/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * fft2.c
 *
 * Code generation for function 'fft2'
 *
 */

/* Include files */
#include "fft2.h"
#include "StandaloneFFTW3Interface.h"
#include "get_rotZ_emxutil.h"
#include "get_rotZ_types.h"
#include "rt_nonfinite.h"
#include "fftw3.h"

/* Function Definitions */
void fft2(const emxArray_real_T *x, emxArray_creal_T *y)
{
  cell_wrap_0 b_index[2];
  emxArray_int32_T *b_r;
  emxArray_int32_T *b_r1;
  emxArray_real_T *xPadded;
  creal_T *y_data;
  const double *x_data;
  int lens[2];
  int ySize[2];
  int dimsIndex;
  int i;
  unsigned int result_idx_1;
  int ySize_idx_0;
  bool guard1;
  x_data = x->data;
  result_idx_1 = (unsigned int)x->size[1];
  lens[0] = 360;
  lens[1] = x->size[1];
  emxInitMatrix_cell_wrap_01(b_index);
  emxInit_real_T(&xPadded, 2);
  emxInit_int32_T(&b_r, 1);
  emxInit_int32_T(&b_r1, 1);
  guard1 = false;
  if (x->size[1] == 0) {
    guard1 = true;
  } else {
    bool b_x;
    bool exitg1;
    b_x = false;
    ySize_idx_0 = 0;
    exitg1 = false;
    while ((!exitg1) && (ySize_idx_0 < 2)) {
      if (lens[ySize_idx_0] == 0) {
        b_x = true;
        exitg1 = true;
      } else {
        ySize_idx_0++;
      }
    }
    if (b_x) {
      guard1 = true;
    } else {
      int b_sign;
      fftw_iodim iodims[2];
      int accInStride;
      int accOutStride;
      ySize[0] = 360;
      ySize[1] = x->size[1];
      b_sign = FFTW_FORWARD;
      iodims[0].n = 0;
      iodims[0].is = 0;
      iodims[0].os = 0;
      iodims[1].n = 0;
      iodims[1].is = 0;
      iodims[1].os = 0;
      dimsIndex = 0;
      accInStride = 1;
      accOutStride = 1;
      for (i = 0; i < 2; i++) {
        b_x = false;
        ySize_idx_0 = 0;
        exitg1 = false;
        while ((!exitg1) && (ySize_idx_0 < 2)) {
          if (i == ySize_idx_0) {
            b_x = true;
            exitg1 = true;
          } else {
            ySize_idx_0++;
          }
        }
        if (b_x) {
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
      fftw_plan plan;
      dimsIndex = y->size[0] * y->size[1];
      y->size[0] = 360;
      y->size[1] = x->size[1];
      emxEnsureCapacity_creal_T(y, dimsIndex);
      y_data = y->data;
      plan = d_StandaloneFFTW3Interface_getC(iodims, b_sign,
                                             (unsigned int)FFTW_PRESERVE_INPUT |
                                                 (unsigned int)FFTW_ESTIMATE,
                                             x, y);
      fftw_execute_dft_r2c(plan, (double *)&x_data[0],
                           (fftw_complex *)&y_data[0]);
      accInStride = x->size[1] / 2 + 2;
      if (accInStride <= x->size[1]) {
        lens[0] = 1;
        lens[1] = accInStride;
        do {
          ySize_idx_0 = 362 - lens[0];
          if (362 - lens[0] == 361) {
            ySize_idx_0 = 1;
          }
          dimsIndex = ((int)result_idx_1 - lens[1]) + 2;
          if (dimsIndex == (int)result_idx_1 + 1) {
            dimsIndex = 1;
          }
          dimsIndex = (ySize_idx_0 + 360 * (dimsIndex - 1)) - 1;
          ySize_idx_0 = (lens[0] + 360 * (lens[1] - 1)) - 1;
          y_data[ySize_idx_0].re = y_data[dimsIndex].re;
          y_data[ySize_idx_0].im = -y_data[dimsIndex].im;
          if (lens[1] == (int)result_idx_1) {
            lens[1] = accInStride;
            lens[0]++;
          } else {
            lens[1]++;
          }
        } while (!(lens[0] == 361));
      }
    }
  }
  if (guard1) {
    dimsIndex = y->size[0] * y->size[1];
    y->size[0] = 360;
    y->size[1] = x->size[1];
    emxEnsureCapacity_creal_T(y, dimsIndex);
    y_data = y->data;
    ySize_idx_0 = 360 * x->size[1];
    for (dimsIndex = 0; dimsIndex < ySize_idx_0; dimsIndex++) {
      y_data[dimsIndex].re = 0.0;
      y_data[dimsIndex].im = 0.0;
    }
  }
  emxFree_int32_T(&b_r1);
  emxFree_int32_T(&b_r);
  emxFree_real_T(&xPadded);
  emxFreeMatrix_cell_wrap_01(b_index);
}

/* End of code generation (fft2.c) */
