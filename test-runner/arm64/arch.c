/*
 * Copyright (C) 2019 The Android Open Source Project
 *
 * Permission is hereby granted, free of charge, to any person
 * obtaining a copy of this software and associated documentation
 * files (the "Software"), to deal in the Software without
 * restriction, including without limitation the rights to use, copy,
 * modify, merge, publish, distribute, sublicense, and/or sell copies
 * of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be
 * included in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS
 * BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
 * ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include <test-runner-arch.h>

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <trusty/smc.h>
#include <trusty/smcall.h>
#include <trusty/trusty_dev.h>

#define GICD_BASE (0x08000000)
#define GICD_CTLR (GICD_BASE + 0x000)
#define GICD_ISENABLER0 (GICD_BASE + 0x100)

#define GICD_CTLR_ARE_NS (1U << 4)

#define GICC_BASE (0x08010000)
#define GICC_CTLR (GICC_BASE + 0x000)

#define GICR_BASE (0x080A0000)
#define GICR_SGI_BASE (GICR_BASE + 0x10000)
#define GICR_ISENABLER0 (GICR_SGI_BASE + 0x0100)
#define GICR_CPU_OFFSET(cpu) ((cpu)*0x20000)

#define REG32(addr) ((volatile uint32_t*)(uintptr_t)(addr))
#define GICDREG_READ(reg) (*REG32((reg)))
#define GICDREG_WRITE(reg, val) (*REG32((reg)) = (val))

#define GICCREG_READ(reg) (*REG32((reg)))
#define GICCREG_WRITE(reg, val) (*REG32((reg)) = (val))

#define GICRREG_READ(cpu, reg) (*REG32((reg) + GICR_CPU_OFFSET(cpu)))
#define GICRREG_WRITE(cpu, reg, val) \
    (*REG32((reg) + GICR_CPU_OFFSET(cpu)) = (val))

static uint32_t doorbell_irq;

int arch_gic_init(struct trusty_dev* trusty_dev, int cpu) {
    if (!cpu) {
        uint32_t ctlr = 0x1;
#if GIC_VERSION > 2
        /*
         * Affinity routing (the bit 4 ARE_NS==1 state) moves
         * EnableGrp1 to bit 1 in GICD_CTLR. We need to check
         * ARE_NS before setting the enable bit.
         */
        if (GICDREG_READ(GICD_CTLR) & GICD_CTLR_ARE_NS) {
            ctlr = 0x2;
        }
#endif
        GICDREG_WRITE(GICD_CTLR, ctlr); /* Enable Non-secure group 1 interrupt */
        doorbell_irq = trusty_fast_call32(trusty_dev, SMC_FC_GET_NEXT_IRQ, 0,
                                          TRUSTY_IRQ_TYPE_DOORBELL, 0);
    }
    if (doorbell_irq >= 32) {
        /*
         * We only support per-cpu doorbell interrupts which are all enabled by
         * GICR_ISENABLER0.
         */
        return -1;
    }
#if GIC_VERSION > 2
    GICRREG_WRITE(cpu, GICR_ISENABLER0, 1U << doorbell_irq);
    GICRREG_WRITE(cpu, GICR_ISENABLER0, 1U << 0); /* skip_cpu0_wfi interrupt */
    __asm__ volatile("msr icc_igrpen1_el1, %0" ::"r"(1UL));
#else
    GICDREG_WRITE(GICD_ISENABLER0, 1U << doorbell_irq);
    GICDREG_WRITE(GICD_ISENABLER0, 1U << 0);
    GICCREG_WRITE(GICC_CTLR, 0x1);
#endif

    return 0;
}

/**
 * get_current_time_ns() - Retrieve the current system time in nanoseconds
 *
 * Reads the ARM physical counter (cntpct_el0) and frequency (cntfrq_el0)
 * registers, performing a 64-bit scaled division to calculate the elapsed
 * time in nanoseconds since boot.
 *
 * Return: The current system time in nanoseconds, or 0 if the counter
 *         frequency is 0.
 */
uint64_t get_current_time_ns(void) {
    uint64_t pct;
    uint64_t frq;
    __asm__ volatile("mrs %0, cntpct_el0" : "=r"(pct));
    __asm__ volatile("mrs %0, cntfrq_el0" : "=r"(frq));
    if (frq == 0) {
        return 0;
    }

    /*
     * Calculate nanoseconds: time_ns = (pct * 10^9) / frq
     *
     * Direct multiplication (pct * 10^9) would overflow uint64_t if pct > 2^64 / 10^9
     * (~1.84e10 ticks, or ~12.8 minutes at 24 MHz).
     *
     * To avoid overflow, split pct using division and modulo by frq:
     * - (pct / frq) * 1000000000ULL: Whole seconds converted to nanoseconds.
     *   Safe from overflow for up to ~584 years (2^64 / 10^9 seconds).
     * - ((pct % frq) * 1000000000ULL) / frq: Remaining ticks in the fractional second.
     *   Since (pct % frq) < frq, (pct % frq) * 10^9 is bounded by frq * 10^9.
     *   Because CNTFRQ_EL0 bits [63:32] are RES0, frq < 2^32, ensuring that
     *   (pct % frq) * 10^9 < 2^32 * 10^9 (~4.29e18), which is guaranteed to fit in
     *   a 64-bit unsigned integer (max ~1.84e19) even in the worst case.
     */
    return (pct / frq) * 1000000000ULL + ((pct % frq) * 1000000000ULL) / frq;
}
