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
#include <trusty/secretkeeper.h>
#include <trusty_unittest.h>

static struct trusty_ipc_dev* g_ipc_dev;

TEST(secretkeeper_test, get_identity) {
    ASSERT_NE(g_ipc_dev, NULL);

    /*
     * Check that Secretkeeper can be connected to.
     */
    int ret = secretkeeper_tipc_init(g_ipc_dev);
    ASSERT_EQ(ret, 0);

    /*
     * Check that we can retrieve the public key and that it has the expected
     * form.
     */
    uint8_t sk_identity[100];
    size_t sk_identity_size = 0;
    ret = secretkeeper_get_identity(sizeof(sk_identity), sk_identity,
                                    &sk_identity_size);
    ASSERT_EQ(ret, 0);

    const size_t ed25519_key_size = 32;
    const uint8_t expected_cbor_prefix[] = {
            /* Map with 4 entries (see PubKeyEd25519) */
            0xa4,
            /* Key type: 1: 1 */
            0x01, 0x01,
            /* Algorithm: 3: -8 */
            0x03, 0x27,
            /* Curve: -1: 6 */
            0x20, 0x06,
            /* Public key: -2, 32 byte bstr (which follows) */
            0x21, 0x58, 0x20};
    const size_t expected_identity_size =
            sizeof(expected_cbor_prefix) + ed25519_key_size;

    EXPECT_EQ(sk_identity_size, expected_identity_size);
    EXPECT_EQ(memcmp(sk_identity, expected_cbor_prefix,
                     sizeof(expected_cbor_prefix)),
              0);

    secretkeeper_tipc_shutdown();

test_abort:;
}

/**
 * run_secretkeeper_test() - Check Secretkeeper connection and identity.
 * @tdev:    Trusty device.
 * @ipc_dev: Trusty IPC device.
 *
 * Return: 0 on success, or a negative error code on failure.
 */
int run_secretkeeper_test(struct trusty_dev* tdev,
                          struct trusty_ipc_dev* ipc_dev) {
    g_ipc_dev = ipc_dev;
    return RUN_ALL_TESTS() ? 0 : -1;
}
