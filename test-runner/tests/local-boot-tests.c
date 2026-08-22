/*
 * Copyright (C) 2026 The Android Open Source Project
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

#include <boot-tests.h>
#include <stddef.h>
#include <string.h>
#include <utils.h>

static const struct boot_test local_boot_tests[] = {
        {"boot_test", run_boot_test},
        {"hwbcc", run_hwbcc_test},
        {"keymaster", run_keymaster_test},
        {"secretkeeper", run_secretkeeper_test},
};

/**
 * run_local_boot_test() - Run a local boot test by name.
 * @name:    Name of the test to run.
 * @tdev:    Trusty device.
 * @ipc_dev: Trusty IPC device.
 *
 * This function looks up a local boot test by name in the registered
 * tests list and runs it if found.
 *
 * Return: 0 on success, or a negative error code on failure (including
 *         if the test was not found).
 */
int run_local_boot_test(const char* name,
                        struct trusty_dev* tdev,
                        struct trusty_ipc_dev* ipc_dev) {
    for (size_t i = 0;
         i < sizeof(local_boot_tests) / sizeof(local_boot_tests[0]); i++) {
        if (strcmp(local_boot_tests[i].name, name) == 0) {
            log_msg("Running local boot test: ");
            log_msg(name);
            log_msg("\n");
            return local_boot_tests[i].run(tdev, ipc_dev);
        }
    }
    log_msg("Local boot test not found: ");
    log_msg(name);
    log_msg("\n");
    return -1;
}
