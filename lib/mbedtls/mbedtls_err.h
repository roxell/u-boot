/* SPDX-License-Identifier: GPL-2.0+ */

#ifndef _MBEDTLS_ERR_H
#define _MBEDTLS_ERR_H

#include <log.h>
#include <linux/err.h>
#include <mbedtls/pkcs7.h>
#include <mbedtls/x509.h>

static inline void *ERR_PTR_MBEDTLS(int ret)
{
	if (ret == MBEDTLS_ERR_PKCS7_ALLOC_FAILED ||
	    ret == MBEDTLS_ERR_X509_ALLOC_FAILED)
		return ERR_PTR(-ENOMEM);

	if (ret < -MAX_ERRNO) {
		log_err("Mbed TLS error -0x%04x\n", -ret);
		ret = -EBADMSG;
	}

	return ERR_PTR(ret);
}

#endif
