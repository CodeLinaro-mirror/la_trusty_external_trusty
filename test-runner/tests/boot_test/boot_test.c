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
#include <trusty_unittest.h>
#include <utils.h>

TEST(boot_test, basic) {
    EXPECT_EQ(1, 1);
}

/**
 * run_boot_test() - Run a simple bootloader-side boot test.
 * @tdev:    Trusty device.
 * @ipc_dev: Trusty IPC device.
 *
 * This test verifies that the local boot test framework is working.
 * It runs the unittest suite containing the boot tests.
 *
 * Return: 0 on success, or a negative error code on failure.
 */
int run_boot_test(struct trusty_dev* tdev, struct trusty_ipc_dev* ipc_dev) {
    return RUN_ALL_TESTS() ? 0 : -1;
}
