#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/*
 * Server BIOS POST & Hardware Monitor Simulation
 *
 * This program simulates:
 * 1. Server BIOS POST flow
 * 2. CPU initialization
 * 3. Memory initialization
 * 4. PCIe link training
 * 5. Thermal check
 * 6. Fan control
 * 7. BIOS event log
 * 8. BMC reporting
 *
 * Compile:
 * gcc -Wall -Wextra -std=c11 main.c -o server_bios_sim
 *
 * Run:
 * ./server_bios_sim
 */

/* ==============================
 * Bit Operation Macros
 * ============================== */

#define SET_BIT(reg, bit)       ((reg) |= (1U << (bit)))
#define CLEAR_BIT(reg, bit)     ((reg) &= ~(1U << (bit)))
#define READ_BIT(reg, bit)      (((reg) >> (bit)) & 1U)

/* ==============================
 * POST Code Definition
 * ============================== */

#define POST_POWER_ON           0x10
#define POST_CPU_INIT           0x20
#define POST_MEMORY_INIT        0x30
#define POST_PCIE_INIT          0x40
#define POST_THERMAL_CHECK      0x50
#define POST_FAN_CONTROL        0x60
#define POST_BMC_REPORT         0x70
#define POST_BOOT_READY         0x80
#define POST_BOOT_FAIL          0xFF

/* ==============================
 * CPU Status Bits
 * ============================== */

#define CPU_PRESENT_BIT         0
#define CPU_INIT_DONE_BIT       1

/* ==============================
 * Memory Status Bits
 * ============================== */

#define MEMORY_PRESENT_BIT      0
#define MEMORY_TRAINING_DONE_BIT 1

/* ==============================
 * PCIe Status Bits
 * ============================== */

#define PCIE_DEVICE_FOUND_BIT   0
#define PCIE_LINK_UP_BIT        1

/* ==============================
 * Fan Status Bits
 * ============================== */

#define FAN_PRESENT_BIT         0
#define FAN_RUNNING_BIT         1
#define FAN_FAIL_BIT            2

/* ==============================
 * Error Status Bits
 * ============================== */

#define ERR_CPU_NOT_FOUND_BIT       0
#define ERR_MEMORY_FAIL_BIT         1
#define ERR_PCIE_LINK_FAIL_BIT      2
#define ERR_TEMP_WARNING_BIT        3
#define ERR_TEMP_CRITICAL_BIT       4
#define ERR_FAN_FAIL_BIT            5

/* ==============================
 * BIOS Event Log Bits
 * ============================== */

#define LOG_CPU_INIT_DONE_BIT       0
#define LOG_MEMORY_INIT_DONE_BIT    1
#define LOG_PCIE_INIT_DONE_BIT      2
#define LOG_TEMP_WARNING_BIT        3
#define LOG_TEMP_CRITICAL_BIT       4
#define LOG_FAN_CONTROL_DONE_BIT    5
#define LOG_BMC_REPORTED_BIT        6
#define LOG_BOOT_READY_BIT          7
#define LOG_BOOT_FAIL_BIT           8

/* ==============================
 * Hardware Register Map
 * ============================== */

typedef struct {
    volatile uint32_t POST_CODE;

    volatile uint32_t CPU_STATUS;
    volatile uint32_t MEMORY_STATUS;
    volatile uint32_t PCIE_STATUS;
    volatile uint32_t FAN_STATUS;

    volatile uint32_t CPU_TEMP;
    volatile uint32_t FAN_SPEED;

    volatile uint32_t ERROR_STATUS;
    volatile uint32_t BIOS_EVENT_LOG;
} SERVER_BIOS_REG;

/* ==============================
 * Test Scenario
 * ============================== */

typedef struct {
    const char *name;

    bool cpu_present;
    bool memory_present;
    bool pcie_device_found;
    bool pcie_link_up;
    bool fan_present;
    bool fan_running;

    uint32_t cpu_temp;
} BIOS_TEST_SCENARIO;

/* ==============================
 * Helper Functions
 * ============================== */

static void bios_set_post_code(SERVER_BIOS_REG *bios, uint32_t post_code)
{
    bios->POST_CODE = post_code;
    printf("[BIOS] POST Code = 0x%02X\n", bios->POST_CODE);
}

static void bios_delay_simulation(void)
{
    /*
     * This is only a fake delay.
     * In real BIOS / firmware, hardware initialization takes time.
     */
    for (volatile int i = 0; i < 1000000; i++) {
        /* do nothing */
    }
}

static void bios_print_line(void)
{
    printf("--------------------------------------------------\n");
}

/* ==============================
 * BIOS Initialization Functions
 * ============================== */

static void bios_power_on(SERVER_BIOS_REG *bios)
{
    bios_print_line();
    printf("[BIOS] Power on detected.\n");
    bios_set_post_code(bios, POST_POWER_ON);
    bios_delay_simulation();
}

static void bios_cpu_init(SERVER_BIOS_REG *bios)
{
    bios_print_line();
    printf("[BIOS] CPU initialization started.\n");

    bios_set_post_code(bios, POST_CPU_INIT);

    if (!READ_BIT(bios->CPU_STATUS, CPU_PRESENT_BIT)) {
        printf("[BIOS][ERROR] CPU not found.\n");
        SET_BIT(bios->ERROR_STATUS, ERR_CPU_NOT_FOUND_BIT);
        return;
    }

    SET_BIT(bios->CPU_STATUS, CPU_INIT_DONE_BIT);
    SET_BIT(bios->BIOS_EVENT_LOG, LOG_CPU_INIT_DONE_BIT);

    printf("[BIOS] CPU initialization completed.\n");

    bios_delay_simulation();
}

static void bios_memory_init(SERVER_BIOS_REG *bios)
{
    bios_print_line();
    printf("[BIOS] Memory initialization started.\n");

    bios_set_post_code(bios, POST_MEMORY_INIT);

    if (!READ_BIT(bios->MEMORY_STATUS, MEMORY_PRESENT_BIT)) {
        printf("[BIOS][ERROR] Memory not found.\n");
        SET_BIT(bios->ERROR_STATUS, ERR_MEMORY_FAIL_BIT);
        return;
    }

    /*
     * Simulate memory training.
     * Real server BIOS usually performs memory detection,
     * timing configuration, and training.
     */
    printf("[BIOS] DDR memory training...\n");

    SET_BIT(bios->MEMORY_STATUS, MEMORY_TRAINING_DONE_BIT);
    SET_BIT(bios->BIOS_EVENT_LOG, LOG_MEMORY_INIT_DONE_BIT);

    printf("[BIOS] Memory initialization completed.\n");

    bios_delay_simulation();
}

static void bios_pcie_init(SERVER_BIOS_REG *bios)
{
    bios_print_line();
    printf("[BIOS] PCIe initialization started.\n");

    bios_set_post_code(bios, POST_PCIE_INIT);

    if (!READ_BIT(bios->PCIE_STATUS, PCIE_DEVICE_FOUND_BIT)) {
        printf("[BIOS][ERROR] PCIe device not found.\n");
        SET_BIT(bios->ERROR_STATUS, ERR_PCIE_LINK_FAIL_BIT);
        return;
    }

    printf("[BIOS] PCIe device detected.\n");
    printf("[BIOS] PCIe link training...\n");

    if (!READ_BIT(bios->PCIE_STATUS, PCIE_LINK_UP_BIT)) {
        printf("[BIOS][ERROR] PCIe link training failed.\n");
        SET_BIT(bios->ERROR_STATUS, ERR_PCIE_LINK_FAIL_BIT);
        return;
    }

    SET_BIT(bios->BIOS_EVENT_LOG, LOG_PCIE_INIT_DONE_BIT);

    printf("[BIOS] PCIe link is up.\n");

    bios_delay_simulation();
}

static void bios_thermal_check(SERVER_BIOS_REG *bios)
{
    bios_print_line();
    printf("[BIOS] Thermal check started.\n");

    bios_set_post_code(bios, POST_THERMAL_CHECK);

    printf("[BIOS] CPU temperature = %u C\n", bios->CPU_TEMP);

    if (bios->CPU_TEMP >= 90) {
        printf("[BIOS][ERROR] CPU temperature critical.\n");

        SET_BIT(bios->ERROR_STATUS, ERR_TEMP_CRITICAL_BIT);
        SET_BIT(bios->BIOS_EVENT_LOG, LOG_TEMP_CRITICAL_BIT);

    } else if (bios->CPU_TEMP >= 75) {
        printf("[BIOS][WARNING] CPU temperature warning.\n");

        SET_BIT(bios->ERROR_STATUS, ERR_TEMP_WARNING_BIT);
        SET_BIT(bios->BIOS_EVENT_LOG, LOG_TEMP_WARNING_BIT);

    } else {
        printf("[BIOS] CPU temperature normal.\n");
    }

    bios_delay_simulation();
}

static void bios_fan_control(SERVER_BIOS_REG *bios)
{
    bios_print_line();
    printf("[BIOS] Fan control started.\n");

    bios_set_post_code(bios, POST_FAN_CONTROL);

    if (!READ_BIT(bios->FAN_STATUS, FAN_PRESENT_BIT)) {
        printf("[BIOS][ERROR] Fan not found.\n");
        SET_BIT(bios->ERROR_STATUS, ERR_FAN_FAIL_BIT);
        SET_BIT(bios->FAN_STATUS, FAN_FAIL_BIT);
        return;
    }

    if (!READ_BIT(bios->FAN_STATUS, FAN_RUNNING_BIT)) {
        printf("[BIOS][ERROR] Fan is not running.\n");
        SET_BIT(bios->ERROR_STATUS, ERR_FAN_FAIL_BIT);
        SET_BIT(bios->FAN_STATUS, FAN_FAIL_BIT);
        return;
    }

    if (bios->CPU_TEMP >= 90) {
        bios->FAN_SPEED = 100;
    } else if (bios->CPU_TEMP >= 75) {
        bios->FAN_SPEED = 70;
    } else {
        bios->FAN_SPEED = 40;
    }

    SET_BIT(bios->BIOS_EVENT_LOG, LOG_FAN_CONTROL_DONE_BIT);

    printf("[BIOS] Fan speed set to %u%%.\n", bios->FAN_SPEED);

    bios_delay_simulation();
}

static void bios_report_to_bmc(SERVER_BIOS_REG *bios)
{
    bios_print_line();
    printf("[BIOS] Reporting system status to BMC.\n");

    bios_set_post_code(bios, POST_BMC_REPORT);

    if (bios->ERROR_STATUS != 0) {
        printf("[BIOS -> BMC] Error Status = 0x%08X\n", bios->ERROR_STATUS);

        if (READ_BIT(bios->ERROR_STATUS, ERR_CPU_NOT_FOUND_BIT)) {
            printf("[BMC] CPU error reported.\n");
        }

        if (READ_BIT(bios->ERROR_STATUS, ERR_MEMORY_FAIL_BIT)) {
            printf("[BMC] Memory error reported.\n");
        }

        if (READ_BIT(bios->ERROR_STATUS, ERR_PCIE_LINK_FAIL_BIT)) {
            printf("[BMC] PCIe error reported.\n");
        }

        if (READ_BIT(bios->ERROR_STATUS, ERR_TEMP_WARNING_BIT)) {
            printf("[BMC] Temperature warning reported.\n");
        }

        if (READ_BIT(bios->ERROR_STATUS, ERR_TEMP_CRITICAL_BIT)) {
            printf("[BMC] Temperature critical error reported.\n");
        }

        if (READ_BIT(bios->ERROR_STATUS, ERR_FAN_FAIL_BIT)) {
            printf("[BMC] Fan failure reported.\n");
        }

    } else {
        printf("[BIOS -> BMC] System health normal.\n");
    }

    SET_BIT(bios->BIOS_EVENT_LOG, LOG_BMC_REPORTED_BIT);

    bios_delay_simulation();
}

static bool bios_boot_check(SERVER_BIOS_REG *bios)
{
    bios_print_line();
    printf("[BIOS] Final boot check started.\n");

    bool cpu_ok = READ_BIT(bios->CPU_STATUS, CPU_INIT_DONE_BIT);
    bool memory_ok = READ_BIT(bios->MEMORY_STATUS, MEMORY_TRAINING_DONE_BIT);
    bool pcie_ok = READ_BIT(bios->PCIE_STATUS, PCIE_LINK_UP_BIT);
    bool fan_ok = READ_BIT(bios->FAN_STATUS, FAN_RUNNING_BIT);

    bool critical_error =
        READ_BIT(bios->ERROR_STATUS, ERR_CPU_NOT_FOUND_BIT) ||
        READ_BIT(bios->ERROR_STATUS, ERR_MEMORY_FAIL_BIT) ||
        READ_BIT(bios->ERROR_STATUS, ERR_PCIE_LINK_FAIL_BIT) ||
        READ_BIT(bios->ERROR_STATUS, ERR_TEMP_CRITICAL_BIT) ||
        READ_BIT(bios->ERROR_STATUS, ERR_FAN_FAIL_BIT);

    if (cpu_ok && memory_ok && pcie_ok && fan_ok && !critical_error) {
        bios_set_post_code(bios, POST_BOOT_READY);
        SET_BIT(bios->BIOS_EVENT_LOG, LOG_BOOT_READY_BIT);

        printf("[BIOS] Boot ready. Handing off to bootloader / OS loader.\n");
        return true;
    }

    bios_set_post_code(bios, POST_BOOT_FAIL);
    SET_BIT(bios->BIOS_EVENT_LOG, LOG_BOOT_FAIL_BIT);

    printf("[BIOS][ERROR] Boot failed.\n");

    return false;
}

/* ==============================
 * Debug Print Functions
 * ============================== */

static void bios_print_binary(uint32_t value)
{
    for (int i = 31; i >= 0; i--) {
        printf("%u", (value >> i) & 1U);

        if (i % 4 == 0) {
            printf(" ");
        }
    }
}

static void bios_print_register_status(const char *name, uint32_t value)
{
    printf("%-16s : 0x%08X | ", name, value);
    bios_print_binary(value);
    printf("\n");
}

static void bios_print_final_status(SERVER_BIOS_REG *bios)
{
    bios_print_line();
    printf("Final Server BIOS Register Status\n");
    bios_print_line();

    printf("POST_CODE        : 0x%02X\n", bios->POST_CODE);
    printf("CPU_TEMP         : %u C\n", bios->CPU_TEMP);
    printf("FAN_SPEED        : %u %%\n", bios->FAN_SPEED);

    bios_print_register_status("CPU_STATUS", bios->CPU_STATUS);
    bios_print_register_status("MEMORY_STATUS", bios->MEMORY_STATUS);
    bios_print_register_status("PCIE_STATUS", bios->PCIE_STATUS);
    bios_print_register_status("FAN_STATUS", bios->FAN_STATUS);
    bios_print_register_status("ERROR_STATUS", bios->ERROR_STATUS);
    bios_print_register_status("BIOS_EVENT_LOG", bios->BIOS_EVENT_LOG);

    bios_print_line();
}

static void bios_print_result(bool boot_success)
{
    if (boot_success) {
        printf("[RESULT] BIOS POST PASSED\n");
    } else {
        printf("[RESULT] BIOS POST FAILED\n");
    }

    bios_print_line();
}

/* ==============================
 * Scenario Setup
 * ============================== */

static void bios_load_scenario(SERVER_BIOS_REG *bios, BIOS_TEST_SCENARIO scenario)
{
    bios->POST_CODE = 0;
    bios->CPU_STATUS = 0;
    bios->MEMORY_STATUS = 0;
    bios->PCIE_STATUS = 0;
    bios->FAN_STATUS = 0;
    bios->CPU_TEMP = scenario.cpu_temp;
    bios->FAN_SPEED = 0;
    bios->ERROR_STATUS = 0;
    bios->BIOS_EVENT_LOG = 0;

    if (scenario.cpu_present) {
        SET_BIT(bios->CPU_STATUS, CPU_PRESENT_BIT);
    }

    if (scenario.memory_present) {
        SET_BIT(bios->MEMORY_STATUS, MEMORY_PRESENT_BIT);
    }

    if (scenario.pcie_device_found) {
        SET_BIT(bios->PCIE_STATUS, PCIE_DEVICE_FOUND_BIT);
    }

    if (scenario.pcie_link_up) {
        SET_BIT(bios->PCIE_STATUS, PCIE_LINK_UP_BIT);
    }

    if (scenario.fan_present) {
        SET_BIT(bios->FAN_STATUS, FAN_PRESENT_BIT);
    }

    if (scenario.fan_running) {
        SET_BIT(bios->FAN_STATUS, FAN_RUNNING_BIT);
    }
}

static void bios_run_scenario(BIOS_TEST_SCENARIO scenario)
{
    SERVER_BIOS_REG bios;

    printf("\n\n");
    printf("==================================================\n");
    printf(" Scenario: %s\n", scenario.name);
    printf("==================================================\n");

    bios_load_scenario(&bios, scenario);

    bios_power_on(&bios);
    bios_cpu_init(&bios);
    bios_memory_init(&bios);
    bios_pcie_init(&bios);
    bios_thermal_check(&bios);
    bios_fan_control(&bios);
    bios_report_to_bmc(&bios);

    bool boot_success = bios_boot_check(&bios);

    bios_print_final_status(&bios);
    bios_print_result(boot_success);
}

/* ==============================
 * Main
 * ============================== */

int main(void)
{
    BIOS_TEST_SCENARIO normal_case = {
        .name = "Normal Boot",
        .cpu_present = true,
        .memory_present = true,
        .pcie_device_found = true,
        .pcie_link_up = true,
        .fan_present = true,
        .fan_running = true,
        .cpu_temp = 65
    };

    BIOS_TEST_SCENARIO thermal_warning_case = {
        .name = "Thermal Warning Boot",
        .cpu_present = true,
        .memory_present = true,
        .pcie_device_found = true,
        .pcie_link_up = true,
        .fan_present = true,
        .fan_running = true,
        .cpu_temp = 82
    };

    BIOS_TEST_SCENARIO critical_temp_case = {
        .name = "Critical Temperature Boot Failure",
        .cpu_present = true,
        .memory_present = true,
        .pcie_device_found = true,
        .pcie_link_up = true,
        .fan_present = true,
        .fan_running = true,
        .cpu_temp = 95
    };

    BIOS_TEST_SCENARIO memory_fail_case = {
        .name = "Memory Initialization Failure",
        .cpu_present = true,
        .memory_present = false,
        .pcie_device_found = true,
        .pcie_link_up = true,
        .fan_present = true,
        .fan_running = true,
        .cpu_temp = 60
    };

    BIOS_TEST_SCENARIO pcie_fail_case = {
        .name = "PCIe Link Failure",
        .cpu_present = true,
        .memory_present = true,
        .pcie_device_found = true,
        .pcie_link_up = false,
        .fan_present = true,
        .fan_running = true,
        .cpu_temp = 60
    };

    BIOS_TEST_SCENARIO fan_fail_case = {
        .name = "Fan Failure",
        .cpu_present = true,
        .memory_present = true,
        .pcie_device_found = true,
        .pcie_link_up = true,
        .fan_present = true,
        .fan_running = false,
        .cpu_temp = 80
    };

    bios_run_scenario(normal_case);
    bios_run_scenario(thermal_warning_case);
    bios_run_scenario(critical_temp_case);
    bios_run_scenario(memory_fail_case);
    bios_run_scenario(pcie_fail_case);
    bios_run_scenario(fan_fail_case);

    return 0;
}