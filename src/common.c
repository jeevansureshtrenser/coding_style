/* common.c - common function library */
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

/*
DESCRIPTION
This library provides functions to read pressure configuration,
process pressure data, and log errors.
INCLUDE FILES: common.h
*/

/* includes */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <common.h>
#include <time.h>

/* defines */

/* typedefs */

/* globals */

/* locals */


/* function definitions */

/*******************************************************************************
* ReadPressureConfig - To read pressure configuration
* 
* DESCRIPTION
* This function updates <pPressureConfig> with the configuration values.  
* 
* PARAMETERS
* \is
* \i <pPressureConfig> 
* [out] A pointer to PRESSURE_CONFIG structure where the configuration will be * stored.
* \ie
* 
* GLOBALS: N/A
* 
* RETURNS:
* \is  
* \i <NO_ERROR> 
* when the value is copied to <pPressureConfig> successfully
* \i <ERROR_INVALID> 
* if the <pPressureConfig> is NULL
* \ie
* ERRNO: N/A
* 
* \INTERNAL 
* This function uses the LOWER_THRESHOLD_LIMIT, UPPER_THRESHOLD_LIMIT,
* OPERATING_RANGE_MIN, OPERATING_RANGE_MAX macro for setting the configuration * values. 
*/ 
STATUS commonPressureConfigRead(
                            PRESSURE_CONFIG *pPressureConfig /* Pointer to pressure configuration */
                        )
{
    STATUS status = NO_ERROR;

    if (pPressureConfig == NULL)
    {
        status = ERROR_INVALID;
    }
    else
    {
        pPressureConfig->iLowerThresholdRange = LOWER_THRESHOLD_LIMIT;
        pPressureConfig->iUpperThresholdRange = UPPER_THRESHOLD_LIMIT;
        pPressureConfig->iLowerOperatingRange = OPERATING_RANGE_MIN;
        pPressureConfig->iUpperOperatingRange = OPERATING_RANGE_MAX;
    }

    return status;
}

/*******************************************************************************
* ProcessData - To process pressure data
* 
* DESCRIPTION
* This function updates <pPressureConfig> with the configuration values.  
* 
* PARAMETERS 
* \is
* \i <pPressureConfig> 
* [out] A pointer to PRESSURE_CONFIG structure where the configuration will be * stored.
* \ie
* 
* GLOBALS: N/A
* 
* RETURNS:
* \is  
* \i <NO_ERROR> 
* when the value is copied to <pPressureConfig> successfully
* \i <ERROR_INVALID> 
* if the <pPressureConfig> is NULL and ReadData failed.
* \i <ERROR_THRESHOLD_MIN>
* if the dataValue is below the lower threshold
* \i <ERROR_THRESHOLD_MAX>
* if the dataValue is above the upper threshold
* \ie
* 
* ERRNO: N/A
*
* \INTERNAL
*/

STATUS commonDataProcess(
                    PRESSURE_CONFIG *pPressureConfig /* Pointer to pressure configuration */
                )
{
    uint32_t dataValue   = DEF_CLEAR;
    STATUS   status      = NO_ERROR;

    if(pPressureConfig == NULL)
    {
        status = ERROR_INVALID;
    }
    else
    {
        /* Valid pointer */
    }

    status = commonPressureDataRead(&dataValue);

    if (status != NO_ERROR)
    {
        status = ERROR_INVALID;
    }
    else
    {
        char dataStr[DATA_STR_MAX_LENGTH];
       
        if (dataValue < (uint32_t)pPressureConfig->iLowerThresholdRange)
        {
            snprintf(dataStr, sizeof(dataStr), "Lower Threshold: %u", dataValue);
            status = ERROR_THRESHOLD_MIN; /* or ERROR_THRESHOLD_MAX based on condition */
        }
        else if (dataValue > (uint32_t)pPressureConfig->iUpperThresholdRange)
        {
            snprintf(dataStr, sizeof(dataStr), "Upper Threshold: %u", dataValue);
            status = ERROR_THRESHOLD_MAX;
        }
        else
        {
            snprintf(dataStr, sizeof(dataStr), "Read value: %u", dataValue);
            status = NO_ERROR;
        }

        commonInfoLog(dataStr);

    }
   
    return status;
}

/*******************************************************************************
* GetDateTimeString - To get current date and time string
* 
* DESCRIPTION
* This function updates dataTimeStr with the current date and time.  
* 
* PARAMETERS 
* \is
* \i <dateTimeStr> 
* [out] A pointer to character array where the date time string will be stored.
* \i <maxLen> 
* [in] Maximum length of the dateTimeStr buffer.
* \ie
* 
* GLOBALS: N/A
* 
* RETURNS:
* \is  
* \i <NO_ERROR> 
* when the value is copied to <dateTimeStr> successfully
* \i <ERROR_INVALID> 
* if the <dateTimeStr> is NULL, <maxLen> is 0, <rawTime> is invalid, or
* <timeInfo> is NULL.
* \ie
* 
* ERRNO: N/A
*
* \INTERNAL
*/
STATUS commonDateTimeStringGet(
                        char *pdateTimeStr,  /*< pointer to character array */
                        size_t maxLen       /* maximum length of the buffer*/
                       )
{
    struct tm *timeInfo = NULL;
    time_t rawTime      = DEF_CLEAR;
    STATUS status       = NO_ERROR;

    if (pdateTimeStr == NULL || maxLen == DEF_CLEAR)
    {
        status = ERROR_INVALID;
    }
    else
    {
        time(&rawTime);
        if(rawTime == FAILURE)
        {
            status = ERROR_INVALID;
        }
        else
        {
            timeInfo = localtime(&rawTime);
            
            if (timeInfo != NULL)
            {
                strftime(pdateTimeStr, maxLen, "%Y-%m-%d %H:%M:%S", timeInfo);
            }
            else
            {
                strncpy(pdateTimeStr, "Unknown Date", maxLen - 1);
                pdateTimeStr[maxLen - 1] = '\0';
            }
        }

    }    

    return status;
}

/*******************************************************************************
* LogError - To print error message
* 
* DESCRIPTION
* This function print the error message with date and time.  
* 
* PARAMETERS 
* \is
* \i <pErrorMsg> 
* [in] A pointer to error message string.
* \ie
* 
* GLOBALS: N/A
* 
* RETURNS:
* \is  
* \i <NO_ERROR> 
* when the value is copied to <dateStr> successfully and error message is
* printed
* \i <ERROR_INVALID> 
* if the <pErrorMsg> is NULL or if the date/time string could not be generated.
* \ie
* 
* ERRNO: N/A
*
* \INTERNAL
*/
STATUS commonErrorLog(
                const char *pErrorMsg /* Pointer to error message string */
               )
{
    char cMessage[MESSAGE_MAX_LENGTH];
    char dateStr[DATE_STR_MAX_LENGTH];
    STATUS status = NO_ERROR;

    if (pErrorMsg == NULL)
    {
        status = ERROR_INVALID;
    }
    else
    {
        /* Valid pointer */
    }

    if (commonDateTimeStringGet(dateStr, sizeof(dateStr)) == NO_ERROR)
    {
        snprintf(cMessage, sizeof(cMessage), "[%s] %s", dateStr, pErrorMsg);
        cMessage[sizeof(cMessage) - 1] = '\0';
    
        printf("Error: %s\n", cMessage);
    }
    else
    {
        status = ERROR_INVALID;
    }

    return status;
}

/*******************************************************************************
* ReadData - To read pressure data
* 
* DESCRIPTION
* This function will read the pressure data and store it in <dataValue>.
* 
* PARAMETERS 
* \is
* \i <dataValue> 
* [out] A pointer to a uint32_t where the pressure data will be stored.
* \ie
* 
* GLOBALS: N/A
* 
* RETURNS:
* \is  
* \i <NO_ERROR> 
* when the value is copied to <dataValue> successfully
* \i <ERROR_INVALID> 
* if the <dataValue> is NULL and ReadData failed.
* \ie
* 
* ERRNO: N/A
*
* \INTERNAL
*/
STATUS commonPressureDataRead(
                    uint32_t *dataValue /* Pointer to store pressure data */
                )
{
    STATUS status = NO_ERROR;

    *dataValue = rand() % 120; /* req: Simulate read data between 0 and 119 */

    if (dataValue == NULL)
    {
        status = ERROR_INVALID;
    }

    return status;
}

/*******************************************************************************
* LogInfo - To print info message
* 
* DESCRIPTION
* This function will print the info message with date and time.  
* 
* PARAMETERS 
* \is
* \i <infoMsg> 
* [in] A pointer to info message string.
* \ie
* 
* GLOBALS: N/A
* 
* RETURNS:
* \is  
* \i <NO_ERROR>
* when the value is copied to <dateStr> successfully and info message is
* printed
* \i <ERROR_INVALID>
* if the <infoMsg> is NULL or if the date/time string could not be generated.
* \ie
* 
* ERRNO: N/A
*
* \INTERNAL
*/
STATUS commonInfoLog(
                const char *infoMsg /* Pointer to info message string */
                )
{
    char cMessage[MESSAGE_MAX_LENGTH];
    char dateStr[DATE_STR_MAX_LENGTH];
    STATUS status = NO_ERROR;

    if (commonDateTimeStringGet(dateStr, sizeof(dateStr)) == NO_ERROR)
    {
        snprintf(cMessage, sizeof(cMessage), "[%s] %s", dateStr, infoMsg);
        cMessage[sizeof(cMessage) - 1] = '\0';
    
        printf("Info: %s\n", cMessage);
    }
    else
    {
        status = ERROR_INVALID;
    }
    
    return status;
}

/* end of common.c */