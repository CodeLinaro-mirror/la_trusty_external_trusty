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

#pragma once

struct trusty_dev;
struct trusty_ipc_dev;

struct boot_test {
    const char* name;
    int (*run)(struct trusty_dev* tdev, struct trusty_ipc_dev* ipc_dev);
};

int run_boot_test(struct trusty_dev* tdev, struct trusty_ipc_dev* ipc_dev);

int run_hwbcc_test(struct trusty_dev* tdev, struct trusty_ipc_dev* ipc_dev);

int run_keymaster_test(struct trusty_dev* tdev, struct trusty_ipc_dev* ipc_dev);

int run_local_boot_test(const char* name,
                        struct trusty_dev* tdev,
                        struct trusty_ipc_dev* ipc_dev);

int run_secretkeeper_test(struct trusty_dev* tdev,
                          struct trusty_ipc_dev* ipc_dev);
