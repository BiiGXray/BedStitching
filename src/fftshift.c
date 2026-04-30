/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * fftshift.c
 *
 * Code generation for function 'fftshift'
 *
 */

/* Include files */
#include "fftshift.h"
#include "get_rotZ_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void fftshift(emxArray_creal_T *x)
{
  creal_T *x_data;
  int b_k;
  int dim;
  int i;
  int j;
  int k;
  x_data = x->data;
  k = 3;
  if (x->size[2] == 1) {
    k = 2;
  }
  for (dim = 0; dim < k; dim++) {
    b_k = 3;
    if (x->size[2] == 1) {
      b_k = 2;
    }
    if (dim + 1 <= b_k) {
      int lowerDim;
      lowerDim = x->size[dim];
      if (lowerDim > 1) {
        int midoffset;
        int npages;
        int vlend2;
        int vspread;
        int vstride;
        vlend2 = (int)((unsigned int)lowerDim >> 1);
        vstride = 1;
        for (b_k = 0; b_k < dim; b_k++) {
          vstride *= x->size[b_k];
        }
        npages = 1;
        lowerDim = dim + 2;
        for (b_k = lowerDim; b_k < 4; b_k++) {
          npages *= x->size[b_k - 1];
        }
        lowerDim = x->size[dim];
        vspread = (lowerDim - 1) * vstride;
        midoffset = vlend2 * vstride - 1;
        if (vlend2 << 1 == lowerDim) {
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
                double xtmp_im;
                double xtmp_re;
                int ic;
                lowerDim = b_k * vstride;
                ic = (i1 + lowerDim) - 1;
                xtmp_re = x_data[ic].re;
                xtmp_im = x_data[ic].im;
                x_data[ic] = x_data[ib + lowerDim];
                lowerDim = ib + b_k * vstride;
                x_data[lowerDim].re = xtmp_re;
                x_data[lowerDim].im = xtmp_im;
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
              double xtmp_im;
              double xtmp_re;
              int ib;
              i1++;
              i2++;
              ib = i1 + midoffset;
              xtmp_re = x_data[ib].re;
              xtmp_im = x_data[ib].im;
              for (b_k = 0; b_k < vlend2; b_k++) {
                int ic;
                ic = ib + vstride;
                lowerDim = (i1 + b_k * vstride) - 1;
                x_data[ib] = x_data[lowerDim];
                x_data[lowerDim] = x_data[ic];
                ib = ic;
              }
              x_data[ib].re = xtmp_re;
              x_data[ib].im = xtmp_im;
            }
          }
        }
      }
    }
  }
}

/* End of code generation (fftshift.c) */
