// SPDX-License-Identifier: GPL-2.0+
/*
 * Entropy source for the TF-PSA-Crypto random generator
 */
#include <dm/uclass.h>
#include <log.h>
#include <rng.h>
#include <mbedtls/platform.h>

int mbedtls_platform_get_entropy(psa_driver_get_entropy_flags_t flags,
				 size_t *estimate_bits,
				 unsigned char *output, size_t output_size)
{
	struct udevice *dev;
	int ret;

	*estimate_bits = 0;

	if (flags)
		return PSA_ERROR_NOT_SUPPORTED;

	ret = uclass_get_device(UCLASS_RNG, 0, &dev);
	if (ret) {
		log_err("Failed to get an rng: %d\n", ret);
		return PSA_ERROR_INSUFFICIENT_ENTROPY;
	}

	ret = dm_rng_read(dev, output, output_size);
	if (ret)
		return PSA_ERROR_INSUFFICIENT_ENTROPY;

	*estimate_bits = 8 * output_size;

	return 0;
}
