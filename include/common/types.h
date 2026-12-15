/**
 * @file types.h
 * @brief Common data types shared by all AutoGuard modules.
 *
 * This header only declares types. State transitions and fault detection
 * are implemented in later PRs.
 */

#ifndef AUTOGUARD_COMMON_TYPES_H
#define AUTOGUARD_COMMON_TYPES_H

/* ------------------------------------------------------------------------- */
/* ECU identifiers                                                           */
/* ------------------------------------------------------------------------- */

/** Identifies each logical ECU (Electronic Control Unit) in the simulation. */
typedef enum
{
    ECU_ID_ADAS = 0,        /**< Adaptive cruise control and emergency braking */
    ECU_ID_POWERTRAIN,      /**< Speed, acceleration and motor control */
    ECU_ID_BATTERY,         /**< Battery Management System (BMS) */
    ECU_ID_SAFETY_MANAGER,  /**< Central safety supervision */
    ECU_ID_DIAGNOSTICS,     /**< Diagnostic trouble code (DTC) management */
    ECU_ID_SECURITY,        /**< Message authentication and intrusion detection */
    ECU_ID_COUNT            /**< Number of ECUs; keep this entry last */
} ecu_id_t;

/* ------------------------------------------------------------------------- */
/* ECU operational states                                                    */
/* ------------------------------------------------------------------------- */

/** Operational state of a single ECU. */
typedef enum
{
    ECU_STATE_INIT = 0,   /**< Starting up, not yet operational */
    ECU_STATE_NORMAL,     /**< Full functionality available */
    ECU_STATE_DEGRADED,   /**< Running with reduced functionality after a fault */
    ECU_STATE_SAFE_STOP,  /**< Bringing its function to a safe state */
    ECU_STATE_OFFLINE     /**< Not responding / not participating */
} ecu_state_t;

/* ------------------------------------------------------------------------- */
/* Vehicle operating states                                                  */
/* ------------------------------------------------------------------------- */

/** Overall operating state of the simulated vehicle. */
typedef enum
{
    VEHICLE_STATE_OFF = 0,  /**< Vehicle powered off */
    VEHICLE_STATE_STANDBY,  /**< Low-power, systems waking up */
    VEHICLE_STATE_READY,    /**< All systems ready, not yet driving */
    VEHICLE_STATE_DRIVE,    /**< Vehicle in motion / drive engaged */
    VEHICLE_STATE_FAULT     /**< A fault prevents normal operation */
} vehicle_state_t;

/* ------------------------------------------------------------------------- */
/* Fault severity levels                                                     */
/* ------------------------------------------------------------------------- */

/** Severity of a detected fault, ordered from least to most severe. */
typedef enum
{
    FAULT_SEVERITY_INFO = 0,  /**< Informational, no action required */
    FAULT_SEVERITY_WARNING,   /**< Abnormal but tolerable condition */
    FAULT_SEVERITY_ERROR,     /**< Function impaired, degraded mode expected */
    FAULT_SEVERITY_CRITICAL   /**< Safety-relevant, safe stop expected */
} fault_severity_t;

/* ------------------------------------------------------------------------- */
/* Internal fault identifiers                                                */
/* ------------------------------------------------------------------------- */

/** Internal fault identifiers used by safety, security and diagnostics. */
typedef enum
{
    FAULT_ID_NONE = 0,                  /**< No fault present */
    FAULT_ID_BRAKE_PEDAL_MISMATCH,      /**< Redundant brake pedal sensors disagree */
    FAULT_ID_RADAR_TIMEOUT,             /**< Radar data not received in time */
    FAULT_ID_BATTERY_OVERTEMP,          /**< Battery temperature too high */
    FAULT_ID_BATTERY_VOLTAGE_RANGE,     /**< Battery voltage out of allowed range */
    FAULT_ID_TASK_DEADLINE_OVERRUN,     /**< A periodic task missed its deadline */
    FAULT_ID_ECU_HEARTBEAT_TIMEOUT,     /**< An ECU stopped sending heartbeats */
    FAULT_ID_CAN_AUTH_FAILURE,          /**< CAN message authentication failed */
    FAULT_ID_CAN_FRESHNESS_FAILURE,     /**< CAN message freshness check failed */
    FAULT_ID_COUNT                      /**< Number of fault IDs; keep this entry last */
} fault_id_t;

#endif /* AUTOGUARD_COMMON_TYPES_H */
