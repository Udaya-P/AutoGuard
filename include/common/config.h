/**
 * @file config.h
 * @brief Centralized simulation configuration for AutoGuard.
 *
 * IMPORTANT: These are EDUCATIONAL SIMULATION PARAMETERS chosen to make the
 * simulator easy to follow. They are NOT industry-mandated safety thresholds
 * and must not be used to configure a real vehicle.
 *
 * Do not change these values silently: document any change in the PR and
 * in docs/requirements.md.
 */

#ifndef AUTOGUARD_COMMON_CONFIG_H
#define AUTOGUARD_COMMON_CONFIG_H

/* ------------------------------------------------------------------------- */
/* Application information                                                   */
/* ------------------------------------------------------------------------- */

#define AUTOGUARD_APP_NAME      "AutoGuard - Automotive ECU Simulator"
#define AUTOGUARD_VERSION_STR   "0.1.0"

/* ------------------------------------------------------------------------- */
/* Periodic task periods (unit: milliseconds)                                */
/* ------------------------------------------------------------------------- */

#define BRAKE_CONTROL_PERIOD_MS        10U
#define POWERTRAIN_CONTROL_PERIOD_MS   10U
#define RADAR_PROCESSING_PERIOD_MS     20U
#define BATTERY_MONITOR_PERIOD_MS      100U
#define WATCHDOG_MONITOR_PERIOD_MS     10U
#define DIAGNOSTICS_PERIOD_MS          500U
#define TELEMETRY_PERIOD_MS            1000U

/* ------------------------------------------------------------------------- */
/* Safety parameters                                                         */
/* ------------------------------------------------------------------------- */

/** Simulated watchdog timeout (unit: milliseconds). */
#define WATCHDOG_TIMEOUT_MS            30U

/**
 * Maximum allowed difference between the two redundant brake pedal sensors
 * (unit: percentage points of pedal travel, 0-100 %).
 */
#define BRAKE_PEDAL_TOLERANCE_PCT      5U

#endif /* AUTOGUARD_COMMON_CONFIG_H */
