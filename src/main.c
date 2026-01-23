/* main.c - main function library */ 
/* 
* Copyright (c) 1984, 1996-1997, 2026 Wind River Systems, Inc. 
* 
* The right to copy, distribute, modify, or otherwise make use 
* of this software may be licensed only pursuant to the terms 
* of an applicable Wind River license agreement. 
*/ 

/* 
modification history --------------------
*/

/*
DESCRIPTION
This library is main entry point for the application.
INCLUDE FILES: common.h
*/

/* includes */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <common.h>
#include <unistd.h>

/* defines */

/* typedefs */

/* globals */

/* locals */


/* function definitions */

/*******************************************************************************
* main - main entry point
* 
* DESCRIPTION
* This function is the main entry point for the application.
* 
* PARAMETERS N/A
* 
* GLOBALS: 
* 
* RETURNS: 
* \is  
* \i <SUCCESS> 
* when there are no errors in reading configuration and processing data
* 
* \i <FAILURE> 
* if there is an error in reading configuration or processing data
* 
* ERRNO: N/A
* 
* \INTERNAL 
* This function uses the ONE_SECOND macro for sleep duration and FOREVER macro * for infinite loop condition.
*/ 
int32_t main(void)
{
    PRESSURE_CONFIG pressureConfig = {DEF_CLEAR};
    STATUS          status = NO_ERROR;

    status = commonPressureConfigRead(&pressureConfig);

    if (status != NO_ERROR)
    {
        commonErrorLog("Failed to read pressure configuration");
        return FAILURE;
    }
    else 
    {
        printf("Pressure configuration read successfully\n");
        printf("Lower Threshold Range: %d\n", pressureConfig.iLowerThresholdRange);
        printf("Upper Threshold Range: %d\n", pressureConfig.iUpperThresholdRange);
        printf("Lower Operating Range: %d\n", pressureConfig.iLowerOperatingRange);
        printf("Upper Operating Range: %d\n", pressureConfig.iUpperOperatingRange);
    }

    while(FOREVER)
    {
        status = commonDataProcess(&pressureConfig);
        
        if (status != NO_ERROR)
        {
            commonErrorLog("Failed to process pressure data");
        }
        else
        {
            /* Processed successfully */
        }

        sleep(ONE_SECOND); /* Sleep for 1 second before next read */
    }

    commonErrorLog("Pressure data processed successfully\n");
    return SUCCESS;
}