/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * get_rotZ_terminate.c
 *
 * Code generation for function 'get_rotZ_terminate'
 *
 */

/* Include files */
#include "get_rotZ_terminate.h"
#include "PlanCacheManager.h"
#include "get_rotZ_data.h"
#include "rt_nonfinite.h"
#include "omp.h"

/* Function Declarations */
static void customAtExit(void);

/* Function Definitions */
static void customAtExit(void)
{
  deallocateCacheManager();
}

void get_rotZ_terminate(void)
{
  customAtExit();
  omp_destroy_nest_lock(&get_rotZ_nestLockGlobal);
  isInitialized_get_rotZ = false;
}

/* End of code generation (get_rotZ_terminate.c) */
