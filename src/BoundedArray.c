/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * BoundedArray.c
 *
 * Code generation for function 'BoundedArray'
 *
 */

/* Include files */
#include "BoundedArray.h"
#include "rt_nonfinite.h"
#include "fftw3.h"

/* Function Definitions */
bool BoundedArray_isequal(const int x_fSize[2], const fftw_iodim x_fData[4],
                          const int y_fSize[2], const fftw_iodim y_fData[4])
{
  int i;
  int i1;
  int i2;
  int k;
  bool result;
  i = (x_fSize[0] >= 1);
  if (x_fSize[1] < 1) {
    k = 0;
  } else {
    k = x_fSize[1];
  }
  i1 = (y_fSize[0] >= 1);
  if (y_fSize[1] < 1) {
    i2 = 0;
  } else {
    i2 = y_fSize[1];
  }
  result = false;
  if ((i == 1) && (k == i2)) {
    result = true;
  }
  if (result && ((i != 0) && (k != 0)) && (i2 != 0)) {
    bool exitg1;
    k = 0;
    exitg1 = false;
    while ((!exitg1) && (k <= i2 - 1)) {
      i = k / i1;
      if ((x_fData[k].os == y_fData[i].os) &&
          (x_fData[k].is == y_fData[i].is) && (x_fData[k].n == y_fData[i].n)) {
        k++;
      } else {
        result = false;
        exitg1 = true;
      }
    }
  }
  return result;
}

bool b_BoundedArray_isequal(const int x_fSize[2], const fftwf_iodim x_fData[4],
                            const int y_fSize[2], const fftwf_iodim y_fData[4])
{
  int i;
  int i1;
  int i2;
  int k;
  bool result;
  i = (x_fSize[0] >= 1);
  if (x_fSize[1] < 1) {
    k = 0;
  } else {
    k = x_fSize[1];
  }
  i1 = (y_fSize[0] >= 1);
  if (y_fSize[1] < 1) {
    i2 = 0;
  } else {
    i2 = y_fSize[1];
  }
  result = false;
  if ((i == 1) && (k == i2)) {
    result = true;
  }
  if (result && ((i != 0) && (k != 0)) && (i2 != 0)) {
    bool exitg1;
    k = 0;
    exitg1 = false;
    while ((!exitg1) && (k <= i2 - 1)) {
      i = k / i1;
      if ((x_fData[k].os == y_fData[i].os) &&
          (x_fData[k].is == y_fData[i].is) && (x_fData[k].n == y_fData[i].n)) {
        k++;
      } else {
        result = false;
        exitg1 = true;
      }
    }
  }
  return result;
}

/* End of code generation (BoundedArray.c) */
