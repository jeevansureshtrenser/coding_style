/* common.h - common header file */ 
/* 
* Copyright (c) 1984, 1996-1997, 2026 Wind River Systems, Inc. 
* 
* The right to copy, distribute, modify, or otherwise make use 
* of this software may be licensed only pursuant to the terms 
* of an applicable Wind River license agreement. 
*/ 

/* 
modification history -------------------- 
01a,12jan26,jmp  created from template
*/

#ifndef __INCcommonh_
#define __INCcommonh_

#include <stdint.h>
#include <stdbool.h>


/*
* BOOT_PARAMS is a structure containing all the fields of the
* VxWorks boot line. The functions in bootLib convert this structure
* to and from the boot line ASCII string.
*/


/* defines */
#define SUCCESS 				(0)
#define FAILURE 				(-1)
#define TRUE 					(1U)
#define FALSE 					(0U)
#define ONE_SECOND 				(1U)  /* in microseconds */
#define FOREVER 				(1U)  /* infinite loop condition */

#define UPPER_THRESHOLD_LIMIT  	(75U)
#define LOWER_THRESHOLD_LIMIT  	(10U)
#define OPERATING_RANGE_MAX   	(105U)
#define OPERATING_RANGE_MIN   	(2U)

#define DEF_CLEAR              	(0U)
#define DATE_STR_MAX_LENGTH		(32U)
#define MESSAGE_MAX_LENGTH		(256U)
#define DATA_STR_MAX_LENGTH		(64U)

/* globals */

/* typedefs */
typedef enum
{
	NO_ERROR,
	ERROR_INVALID,
	ERROR_THRESHOLD_MIN,
	ERROR_THRESHOLD_MAX
}STATUS;


typedef enum
{
	NORMAL_STATE,
	ERROR_STATE,
	SAFE_STATE,
}STATE;

typedef struct
{
	uint32_t     iLowerThresholdRange;
	uint32_t     iUpperThresholdRange;
	uint32_t     iLowerOperatingRange;
	uint32_t     iUpperOperatingRange;

}PRESSURE_CONFIG;

/* function declarations */
extern STATUS   commonPressureConfigRead(PRESSURE_CONFIG *pressureConfig);
extern STATUS   commonDataProcess(PRESSURE_CONFIG *pressureConfig);
extern STATUS   commonErrorLog(const char *errorMsg);
extern STATUS   commonInfoLog(const char *infoMsg);
extern STATUS   commonPressureDataRead(uint32_t *dataValue);
extern STATUS   commonDateTimeStringGet(char *pdateTimeStr, size_t maxLen);

#endif /* __INCcommonh_ */