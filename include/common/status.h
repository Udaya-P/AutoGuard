/**
 * @file status.h
 * @brief Common return status codes for AutoGuard functions.
 *
 * Functions that can fail return an ag_status_t so callers can check the
 * result explicitly. The AG_ prefix avoids clashes with system headers.
 */

#ifndef AUTOGUARD_COMMON_STATUS_H
#define AUTOGUARD_COMMON_STATUS_H

typedef enum
{
    AG_STATUS_OK = 0,             /**< Operation completed successfully */
    AG_STATUS_INVALID_ARGUMENT,   /**< A parameter was NULL or out of range */
    AG_STATUS_NOT_INITIALIZED,    /**< Module used before initialization */
    AG_STATUS_TIMEOUT,            /**< Operation did not complete in time */
    AG_STATUS_BUFFER_FULL,        /**< No space left in a queue or buffer */
    AG_STATUS_COMM_FAILURE,       /**< Communication (e.g. CAN) failed */
    AG_STATUS_INTERNAL_ERROR      /**< Unexpected internal condition */
} ag_status_t;

#endif /* AUTOGUARD_COMMON_STATUS_H */
