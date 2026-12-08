/* SPDX-License-Identifier: GPL-2.0+ */
/*
 * MbedTLS config file
 *
 * Derived from the MbedTLS internal config file,
 * for more information about each build option,
 * please refer to:
 * external/mbedtls/include/mbedtls/mbedtls_config.h
 *
 * The crypto options are in tf_psa_crypto_def_config.h.
 *
 * Copyright (c) 2024 Linaro Limited
 * Author: Raymond Mao <raymond.mao@linaro.org>
 */

#define MBEDTLS_CONFIG_VERSION 0x04000000

#if CONFIG_IS_ENABLED(MBEDTLS_LIB)

#if CONFIG_IS_ENABLED(MBEDTLS_LIB_X509)

#if CONFIG_IS_ENABLED(X509_CERTIFICATE_PARSER)
#define MBEDTLS_X509_USE_C
#define MBEDTLS_X509_CRT_PARSE_C
#define MBEDTLS_X509_CRL_PARSE_C
#endif

#if CONFIG_IS_ENABLED(PKCS7_MESSAGE_PARSER)
#define MBEDTLS_PKCS7_C
#endif

#endif /* #if CONFIG_IS_ENABLED(MBEDTLS_LIB_X509) */

#if CONFIG_IS_ENABLED(MBEDTLS_LIB_TLS)
#define MBEDTLS_SSL_CLI_C
#define MBEDTLS_SSL_TLS_C
#define MBEDTLS_SSL_PROTO_TLS1_2
#if CONFIG_IS_ENABLED(X509_CERTIFICATE_PARSER)
#define MBEDTLS_SSL_SERVER_NAME_INDICATION
#endif
#define MBEDTLS_KEY_EXCHANGE_PSK_ENABLED

#if CONFIG_IS_ENABLED(X509_CERTIFICATE_PARSER) && \
	CONFIG_IS_ENABLED(RSA_PUBLIC_KEY_PARSER)
#define MBEDTLS_KEY_EXCHANGE_ECDHE_RSA_ENABLED
#endif

#if CONFIG_IS_ENABLED(ECDSA_MBEDTLS) && \
	CONFIG_IS_ENABLED(X509_CERTIFICATE_PARSER)
#define MBEDTLS_KEY_EXCHANGE_ECDHE_ECDSA_ENABLED
#endif

#endif /* #if CONFIG_IS_ENABLED(MBEDTLS_LIB_TLS) */

#endif /* #if CONFIG_IS_ENABLED(MBEDTLS_LIB) */
