/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * linspace.c
 *
 * Code generation for function 'linspace'
 *
 */

/* Include files */
#include "linspace.h"
#include "get_rotZ_emxutil.h"
#include "get_rotZ_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void linspace(double n, emxArray_real_T *y)
{
  double *y_data;
  int k;
  int y_tmp_tmp;
  y_tmp_tmp = y->size[0] * y->size[1];
  y->size[0] = 1;
  y->size[1] = (int)n;
  emxEnsureCapacity_real_T(y, y_tmp_tmp);
  y_data = y->data;
  if ((int)n >= 1) {
    y_tmp_tmp = (int)n - 1;
    y_data[(int)n - 1] = 1.0;
    if (y->size[1] >= 2) {
      y_data[0] = -1.0;
      if (y->size[1] >= 3) {
        double d2scaled;
        d2scaled = 1.0 / ((double)y->size[1] - 1.0);
        for (k = 2; k <= y_tmp_tmp; k++) {
          y_data[k - 1] = (double)(((k << 1) - y->size[1]) - 1) * d2scaled;
        }
        if ((y->size[1] & 1) == 1) {
          y_data[y->size[1] >> 1] = 0.0;
        }
      }
    }
  }
}

/* End of code generation (linspace.c) */
