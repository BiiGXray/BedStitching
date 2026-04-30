/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * get_rotZ_initialize.c
 *
 * Code generation for function 'get_rotZ_initialize'
 *
 */

/* Include files */
#include "get_rotZ_initialize.h"
#include "CoderTimeAPI.h"
#include "PlanCacheManager.h"
#include "get_rotZ_data.h"
#include "rt_nonfinite.h"
#include "timeKeeper.h"
#include "omp.h"

/* Function Definitions */
void get_rotZ_initialize(void)
{
  omp_init_nest_lock(&get_rotZ_nestLockGlobal);
  d_getSingletonDoubleBoundedArra();
  d_getSingletonSingleBoundedArra();
  c_CoderTimeAPI_callCoderClockGe();
  timeKeeper_init();
  isInitialized_get_rotZ = true;
}

/* End of code generation (get_rotZ_initialize.c) */
