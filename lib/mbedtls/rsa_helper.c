// SPDX-License-Identifier: GPL-2.0+
/*
 * RSA helper functions using MbedTLS
 *
 * Copyright (c) 2024 Linaro Limited
 * Author: Raymond Mao <raymond.mao@linaro.org>
 */

#include <linux/err.h>
#include <crypto/internal/rsa.h>
#include <mbedtls/asn1.h>

static int rsa_get_integer(unsigned char **p, const unsigned char *end,
			   const u8 **value, size_t *value_sz)
{
	size_t len;
	int ret;

	ret = mbedtls_asn1_get_tag(p, end, &len, MBEDTLS_ASN1_INTEGER);
	if (ret || !len)
		return -EINVAL;

	*value = *p;
	*value_sz = len;
	*p += len;

	return 0;
}

/**
 * rsa_parse_pub_key() - decodes the BER encoded buffer and stores in the
 *                       provided struct rsa_key, pointers to the raw key as is,
 *                       so that the caller can copy it or MPI parse it, etc.
 *
 * @rsa_key:	struct rsa_key key representation
 * @key:	key in BER format
 * @key_len:	length of key
 *
 * Return:	0 on success or error code in case of error
 */
int rsa_parse_pub_key(struct rsa_key *rsa_key, const void *key,
		      unsigned int key_len)
{
	unsigned char *p = (unsigned char *)key;
	const unsigned char *end = p + key_len;
	size_t len;
	int ret;

	ret = mbedtls_asn1_get_tag(&p, end, &len,
				   MBEDTLS_ASN1_CONSTRUCTED |
				   MBEDTLS_ASN1_SEQUENCE);
	if (ret || p + len != end)
		return -EINVAL;

	ret = rsa_get_integer(&p, end, &rsa_key->n, &rsa_key->n_sz);
	if (ret)
		return ret;

	ret = rsa_get_integer(&p, end, &rsa_key->e, &rsa_key->e_sz);
	if (ret)
		return ret;

	if (p != end || rsa_key->e_sz > rsa_key->n_sz)
		return -EINVAL;

	return 0;
}
