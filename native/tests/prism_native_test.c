#include "../include/prism_native_abi.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static PrismNativeLimits default_limits(void) {
    PrismNativeLimits lim;
    lim.max_width = 4096;
    lim.max_height = 4096;
    lim.max_pixels = 16777216ull;
    lim.max_decoded_bytes = 64ull * 1024ull * 1024ull;
    lim.max_output_bytes = 64ull * 1024ull * 1024ull;
    lim.max_metadata_bytes = 4ull * 1024ull * 1024ull;
    lim.max_work_ms = 5000;
    return lim;
}

static void fill_test_rgba(uint8_t *buf, uint32_t w, uint32_t h) {
    for (uint32_t y = 0; y < h; y++) {
        for (uint32_t x = 0; x < w; x++) {
            size_t idx = ((size_t)y * (size_t)w + (size_t)x) * 4u;
            buf[idx + 0] = (uint8_t)((x * 17u) & 255u);
            buf[idx + 1] = (uint8_t)((y * 29u) & 255u);
            buf[idx + 2] = (uint8_t)(((x + y) * 11u) & 255u);
            buf[idx + 3] = 255u;
        }
    }
}

int main(void) {
    assert(prism_native_abi_version() == PRISM_NATIVE_ABI_VERSION);

    const uint32_t W = 16;
    const uint32_t H = 12;
    uint8_t rgba[16 * 12 * 4];
    fill_test_rgba(rgba, W, H);

    PrismNativeLimits lim = default_limits();
    PrismNativeError err;
    PrismNativeBuffer enc;
    PrismNativeBuffer dec;

#if defined(PRISM_HAVE_JPEG) && PRISM_HAVE_JPEG
    assert(prism_native_jpeg_encode(rgba, sizeof(rgba), W, H, W * 4u, 4, 95, 0, &lim, &enc, &err) == PRISM_NATIVE_OK);
    assert(enc.data != NULL && enc.len > 10);
    assert(prism_native_jpeg_decode(enc.data, enc.len, &lim, 1, &dec, &err) == PRISM_NATIVE_OK);
    assert(dec.width == W && dec.height == H && dec.channels == 3);
    prism_native_free_buffer(&dec);

    /* Corrupt JPEG must fail cleanly via setjmp without aborting */
    const uint8_t bad_jpeg[8] = {0xFF, 0xD8, 0xFF, 0xE0, 0x00, 0x01, 0x00, 0x00};
    assert(prism_native_jpeg_decode(bad_jpeg, sizeof(bad_jpeg), &lim, 1, &dec, &err) == PRISM_NATIVE_ERR_CORRUPT_DATA);

    /* Limit check */
    PrismNativeLimits tiny = lim;
    tiny.max_width = 8;
    assert(prism_native_jpeg_decode(enc.data, enc.len, &tiny, 1, &dec, &err) == PRISM_NATIVE_ERR_RESOURCE_LIMIT);
    prism_native_free_buffer(&enc);
    printf("prism_native_test: JPEG ok\n");
#endif

#if defined(PRISM_HAVE_WEBP) && PRISM_HAVE_WEBP
    assert(prism_native_webp_encode(rgba, sizeof(rgba), W, H, W * 4u, 4, 100, 1, &lim, &enc, &err) == PRISM_NATIVE_OK);
    assert(enc.data != NULL && enc.len > 12);
    assert(prism_native_webp_decode(enc.data, enc.len, &lim, &dec, &err) == PRISM_NATIVE_OK);
    assert(dec.width == W && dec.height == H && dec.channels == 4);
    assert(memcmp(dec.data, rgba, sizeof(rgba)) == 0);
    prism_native_free_buffer(&dec);

    PrismNativeLimits tiny_out = lim;
    tiny_out.max_output_bytes = 8;
    assert(prism_native_webp_encode(rgba, sizeof(rgba), W, H, W * 4u, 4, 100, 1, &tiny_out, &dec, &err) == PRISM_NATIVE_ERR_RESOURCE_LIMIT);
    prism_native_free_buffer(&enc);
    printf("prism_native_test: WebP ok\n");
#endif

#if defined(PRISM_HAVE_TIFF) && PRISM_HAVE_TIFF
    assert(prism_native_tiff_encode(rgba, sizeof(rgba), W, H, W * 4u, 4, 1, &lim, &enc, &err) == PRISM_NATIVE_OK);
    assert(enc.data != NULL && enc.len > 16);
    assert(prism_native_tiff_decode(enc.data, enc.len, &lim, &dec, &err) == PRISM_NATIVE_OK);
    assert(dec.width == W && dec.height == H && dec.channels == 4);
    assert(memcmp(dec.data, rgba, sizeof(rgba)) == 0);
    prism_native_free_buffer(&dec);

    const uint8_t bad_tiff[8] = {'I', 'I', 42, 0, 99, 0, 0, 0};
    assert(prism_native_tiff_decode(bad_tiff, sizeof(bad_tiff), &lim, &dec, &err) == PRISM_NATIVE_ERR_CORRUPT_DATA);
    prism_native_free_buffer(&enc);
    printf("prism_native_test: TIFF ok\n");
#endif

    printf("prism_native_test-ok\n");
    return 0;
}
