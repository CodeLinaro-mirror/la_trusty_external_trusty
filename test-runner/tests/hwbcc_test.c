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
#include <string.h>
#include <trusty/hwbcc.h>
#include <trusty_unittest.h>

static struct trusty_ipc_dev* g_ipc_dev;

TEST(hwbcc_test, get_dice_artifacts_and_deprivilege) {
    ASSERT_NE(g_ipc_dev, NULL);

    /*
     * Check that HWBCC can be connected to.
     */
    int ret = hwbcc_tipc_init(g_ipc_dev);
    ASSERT_EQ(ret, 0);

    uint8_t dice_artifacts[HWBCC_MAX_RESP_PAYLOAD_SIZE];
    size_t resp_payload_size = 0;
    ret = hwbcc_get_dice_artifacts(0, dice_artifacts, sizeof(dice_artifacts),
                                   &resp_payload_size);
    ASSERT_EQ(ret, 0);

    /*
     * dice_artifacts expects the following CBOR encoded structure.
     * Since the implementation of hwbcc_get_dice_artifacts serves only the
     * non-secure world, Bcc is not present in the returned dice_artifacts.
     * We calculate the expected size, including CBOR header sizes.
     * BccHandover = {
     *      1 : bstr .size 32,	// CDI_Attest
     *      2 : bstr .size 32,	// CDI_Seal
     *      ? 3 : Bcc,            // Cert_Chain
     * }
     * Bcc = [
     *      PubKeyEd25519, // UDS (Unique Device Secret)
     *      + BccEntry,    // Root -> leaf
     *  ]
     */
    size_t DICE_CDI_SIZE = 32;
    size_t bcc_handover_size = 2 * DICE_CDI_SIZE + 7 /*CBOR tags*/;

    EXPECT_EQ(resp_payload_size, bcc_handover_size);

    /*
     * Note: In ABL, `hwbcc_ns_deprivilege` needs to be called
     * after retrieving dice artifacts.
     */
    ret = hwbcc_ns_deprivilege();
    ASSERT_EQ(ret, 0);

    /*
     * Close the first connection and try to connect again, which should fail
     * due to the deprivilege call.
     */
    hwbcc_tipc_shutdown();

    ret = hwbcc_tipc_init(g_ipc_dev);
    ASSERT_EQ(ret, 0);

    memset(dice_artifacts, 0, sizeof(dice_artifacts));
    resp_payload_size = 0;
    ret = hwbcc_get_dice_artifacts(0, dice_artifacts, sizeof(dice_artifacts),
                                   &resp_payload_size);
    EXPECT_NE(ret, 0);

    hwbcc_tipc_shutdown();

test_abort:;
}

/**
 * run_hwbcc_test() - Check that HWBCC can be connected to and deprivileged.
 * @tdev:    Trusty device.
 * @ipc_dev: Trusty IPC device.
 *
 * Return: 0 on success, or a negative error code on failure.
 */
int run_hwbcc_test(struct trusty_dev* tdev, struct trusty_ipc_dev* ipc_dev) {
    g_ipc_dev = ipc_dev;
    return RUN_ALL_TESTS() ? 0 : -1;
}
