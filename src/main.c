/**
 * @file main.c
 * @brief AutoGuard application entry point.
 *
 * PR #1: prints the project banner and the configured simulation
 * parameters. No ECU, scheduling or watchdog logic is running yet.
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "common/config.h"
#include "common/types.h"

/** Display name of each planned ECU, indexed by ecu_id_t. */
static const char *const ECU_NAMES[ECU_ID_COUNT] = {
    [ECU_ID_ADAS]           = "ADAS ECU",
    [ECU_ID_POWERTRAIN]     = "Powertrain ECU",
    [ECU_ID_BATTERY]        = "Battery Management ECU",
    [ECU_ID_SAFETY_MANAGER] = "Safety Manager",
    [ECU_ID_DIAGNOSTICS]    = "Diagnostics ECU",
    [ECU_ID_SECURITY]       = "Security ECU",
};

/** One row of the task configuration table. */
typedef struct
{
    const char *name;   /**< Human-readable task name */
    uint32_t period_ms; /**< Task period (unit: milliseconds) */
} task_info_t;

/** Planned periodic tasks, values taken from common/config.h. */
static const task_info_t TASKS[] = {
    {"Brake Control",       BRAKE_CONTROL_PERIOD_MS},
    {"Powertrain Control",  POWERTRAIN_CONTROL_PERIOD_MS},
    {"Radar Processing",    RADAR_PROCESSING_PERIOD_MS},
    {"Battery Monitoring",  BATTERY_MONITOR_PERIOD_MS},
    {"Watchdog Monitoring", WATCHDOG_MONITOR_PERIOD_MS},
    {"Diagnostics",         DIAGNOSTICS_PERIOD_MS},
    {"Telemetry",           TELEMETRY_PERIOD_MS},
};

#define TASK_COUNT (sizeof(TASKS) / sizeof(TASKS[0]))

static void print_banner(void)
{
    printf("========================================\n");
    printf(" %s\n", AUTOGUARD_APP_NAME);
    printf(" Version: %s\n", AUTOGUARD_VERSION_STR);
    printf("========================================\n\n");
    printf("Mode: Software Simulation\n\n");
}

static void print_planned_ecus(void)
{
    printf("Planned ECU Modules (not yet running):\n");
    for (uint32_t i = 0U; i < (uint32_t)ECU_ID_COUNT; i++)
    {
        printf("  [%u] %s\n", (unsigned int)(i + 1U), ECU_NAMES[i]);
    }
    printf("\n");
}

static void print_task_config(void)
{
    printf("Task Configuration:\n");
    for (size_t i = 0U; i < TASK_COUNT; i++)
    {
        printf("  %-20s: %u ms\n", TASKS[i].name, (unsigned int)TASKS[i].period_ms);
    }
    printf("\n");
}

static void print_safety_config(void)
{
    printf("Safety Configuration:\n");
    printf("  %-20s: %u ms\n", "Watchdog Timeout", (unsigned int)WATCHDOG_TIMEOUT_MS);
    printf("  %-20s: %u percentage points\n", "Pedal Tolerance",
           (unsigned int)BRAKE_PEDAL_TOLERANCE_PCT);
    printf("\n");
}

int main(void)
{
    print_banner();
    print_planned_ecus();
    print_task_config();
    print_safety_config();

    printf("[INIT] Project initialization successful.\n");
    return EXIT_SUCCESS;
}
