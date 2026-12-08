# SPDX-License-Identifier: GPL-2.0+
#
# Copyright (c) 2024 Linaro Limited
# Author: Raymond Mao <raymond.mao@linaro.org>

MBEDTLS_LIB_DIR = external/mbedtls/library

# U-Boot is not a Unix-like platform, there is no getpid() or fork()
ccflags-y += -U__unix__ -U__unix -Uunix

# shim layer for hash
obj-$(CONFIG_$(PHASE_)MD5_MBEDTLS) += md5.o
obj-$(CONFIG_$(PHASE_)SHA1_MBEDTLS) += sha1.o
obj-$(CONFIG_$(PHASE_)SHA256_MBEDTLS) += sha256.o
obj-$(CONFIG_$(PHASE_)SHA512_MBEDTLS) += sha512.o

# shim layer for ecdsa verify
obj-$(CONFIG_$(PHASE_)ECDSA_VERIFY_MBEDTLS) += ecdsa.o

# x509 libraries
obj-$(CONFIG_$(PHASE_)ASYMMETRIC_PUBLIC_KEY_MBEDTLS) += \
	public_key.o
obj-$(CONFIG_$(PHASE_)X509_CERTIFICATE_PARSER_MBEDTLS) += \
	x509_cert_parser.o
obj-$(CONFIG_$(PHASE_)PKCS7_MESSAGE_PARSER_MBEDTLS) += pkcs7_parser.o
obj-$(CONFIG_$(PHASE_)MSCODE_PARSER_MBEDTLS) += mscode_parser.o
obj-$(CONFIG_$(PHASE_)RSA_PUBLIC_KEY_PARSER_MBEDTLS) += rsa_helper.o

# MbedTLS crypto library
TF_PSA_DIR = external/tf-psa-crypto
BUILTIN_DIR = $(TF_PSA_DIR)/drivers/builtin/src

# Files that Mbed TLS makes with Python scripts, see requirements.txt
GEN_DIR = generated
TF_PSA_SRC = $(srctree)/$(src)/$(TF_PSA_DIR)
MBEDTLS_SRC = $(srctree)/$(src)/external/mbedtls
FRAMEWORK_SCRIPTS = $(srctree)/$(src)/external/framework/scripts

ccflags-y += -I$(obj)/$(GEN_DIR)
clean-files += $(GEN_DIR)

quiet_cmd_gen_psa_wrappers = GEN     $(obj)/$(GEN_DIR)/psa_crypto_driver_wrappers*
      cmd_gen_psa_wrappers = mkdir -p $(obj)/$(GEN_DIR) && \
	PYTHONPATH=$(FRAMEWORK_SCRIPTS) $(PYTHON3) \
	$(TF_PSA_SRC)/scripts/generate_driver_wrappers.py \
	--project-root $(TF_PSA_SRC) $(obj)/$(GEN_DIR)

$(obj)/$(GEN_DIR)/psa_crypto_driver_wrappers.h: \
		$(TF_PSA_SRC)/scripts/generate_driver_wrappers.py \
		$(wildcard $(TF_PSA_SRC)/scripts/data_files/driver_templates/*) \
		$(wildcard $(TF_PSA_SRC)/scripts/data_files/driver_jsons/*)
	$(call cmd,gen_psa_wrappers)

# The same script makes both files
$(obj)/$(GEN_DIR)/psa_crypto_driver_wrappers_no_static.c: \
		$(obj)/$(GEN_DIR)/psa_crypto_driver_wrappers.h ;

$(obj)/$(TF_PSA_DIR)/core/psa_crypto.o: \
		$(obj)/$(GEN_DIR)/psa_crypto_driver_wrappers.h

quiet_cmd_gen_ssl_debug = GEN     $@
      cmd_gen_ssl_debug = mkdir -p $(obj)/$(GEN_DIR) && \
	$(PYTHON3) $(FRAMEWORK_SCRIPTS)/generate_ssl_debug_helpers.py \
	--mbedtls-root $(MBEDTLS_SRC) $(obj)/$(GEN_DIR)

$(obj)/$(GEN_DIR)/ssl_debug_helpers_generated.c: \
		$(FRAMEWORK_SCRIPTS)/generate_ssl_debug_helpers.py \
		$(MBEDTLS_SRC)/include/mbedtls/ssl.h
	$(call cmd,gen_ssl_debug)

obj-$(CONFIG_$(XPL_)MBEDTLS_LIB) += mbedtls_lib_crypto.o
mbedtls_lib_crypto-y := \
	$(TF_PSA_DIR)/platform/platform_util.o \
	$(TF_PSA_DIR)/utilities/constant_time.o \
	$(TF_PSA_DIR)/extras/md.o

mbedtls_lib_crypto-$(CONFIG_$(PHASE_)MD5_MBEDTLS) += $(BUILTIN_DIR)/md5.o
mbedtls_lib_crypto-$(CONFIG_$(PHASE_)SHA1_MBEDTLS) += $(BUILTIN_DIR)/sha1.o
mbedtls_lib_crypto-$(CONFIG_$(PHASE_)SHA256_MBEDTLS) += $(BUILTIN_DIR)/sha256.o
mbedtls_lib_crypto-$(CONFIG_$(PHASE_)SHA512_MBEDTLS) += $(BUILTIN_DIR)/sha512.o

# PSA crypto core, for HKDF, X509 and TLS
ifneq ($(CONFIG_$(PHASE_)HKDF_MBEDTLS)$(CONFIG_$(XPL_)MBEDTLS_LIB_X509)$(CONFIG_$(XPL_)MBEDTLS_LIB_TLS),)
mbedtls_lib_crypto-y += \
	platform_entropy.o \
	$(TF_PSA_DIR)/core/psa_crypto.o \
	$(TF_PSA_DIR)/core/psa_crypto_client.o \
	$(GEN_DIR)/psa_crypto_driver_wrappers_no_static.o \
	$(TF_PSA_DIR)/core/psa_crypto_random.o \
	$(TF_PSA_DIR)/core/psa_crypto_slot_management.o \
	$(TF_PSA_DIR)/core/psa_util.o \
	$(BUILTIN_DIR)/psa_crypto_hash.o \
	$(BUILTIN_DIR)/psa_crypto_mac.o \
	$(BUILTIN_DIR)/psa_crypto_ecp.o \
	$(BUILTIN_DIR)/psa_crypto_rsa.o \
	$(BUILTIN_DIR)/psa_util_internal.o \
	$(BUILTIN_DIR)/ctr_drbg.o \
	$(BUILTIN_DIR)/entropy.o \
	$(BUILTIN_DIR)/entropy_poll.o \
	$(BUILTIN_DIR)/aes.o \
	$(BUILTIN_DIR)/block_cipher.o
endif

# MbedTLS X509 library
obj-$(CONFIG_$(XPL_)MBEDTLS_LIB_X509) += mbedtls_lib_x509.o
mbedtls_lib_x509-y := $(MBEDTLS_LIB_DIR)/x509.o $(MBEDTLS_LIB_DIR)/x509_oid.o
mbedtls_lib_x509-$(CONFIG_$(PHASE_)ECC_MBEDTLS) += \
	$(BUILTIN_DIR)/ecp.o \
	$(BUILTIN_DIR)/ecp_curves.o \
	$(TF_PSA_DIR)/extras/pk_ecc.o
mbedtls_lib_x509-$(CONFIG_$(PHASE_)ECDSA_MBEDTLS) += \
	$(BUILTIN_DIR)/ecdsa.o
mbedtls_lib_x509-$(CONFIG_$(PHASE_)BIGNUM_MBEDTLS) += \
	$(BUILTIN_DIR)/bignum.o \
	$(BUILTIN_DIR)/bignum_core.o
mbedtls_lib_x509-$(CONFIG_$(PHASE_)ASN1_DECODER_MBEDTLS) += \
	$(TF_PSA_DIR)/utilities/asn1parse.o \
	$(TF_PSA_DIR)/utilities/asn1write.o \
	$(TF_PSA_DIR)/utilities/oid.o
mbedtls_lib_x509-$(CONFIG_$(PHASE_)RSA_PUBLIC_KEY_PARSER_MBEDTLS) += \
	$(BUILTIN_DIR)/rsa.o \
	$(BUILTIN_DIR)/rsa_alt_helpers.o \
	$(TF_PSA_DIR)/extras/pk_rsa.o
mbedtls_lib_x509-$(CONFIG_$(PHASE_)ASYMMETRIC_PUBLIC_KEY_MBEDTLS) += \
	$(TF_PSA_DIR)/extras/pk.o \
	$(TF_PSA_DIR)/extras/pk_wrap.o \
	$(TF_PSA_DIR)/extras/pkparse.o
mbedtls_lib_x509-$(CONFIG_$(PHASE_)X509_CERTIFICATE_PARSER_MBEDTLS) += \
	$(MBEDTLS_LIB_DIR)/x509_crl.o \
	$(MBEDTLS_LIB_DIR)/x509_crt.o
mbedtls_lib_x509-$(CONFIG_$(PHASE_)PKCS7_MESSAGE_PARSER_MBEDTLS) += \
	$(MBEDTLS_LIB_DIR)/pkcs7.o

#mbedTLS TLS support
obj-$(CONFIG_$(XPL_)MBEDTLS_LIB_TLS) += mbedtls_lib_tls.o
mbedtls_lib_tls-y := \
	$(MBEDTLS_LIB_DIR)/mps_reader.o \
	$(MBEDTLS_LIB_DIR)/mps_trace.o \
	$(MBEDTLS_LIB_DIR)/net_sockets.o \
	$(MBEDTLS_LIB_DIR)/ssl_cache.o \
	$(MBEDTLS_LIB_DIR)/ssl_ciphersuites.o \
	$(MBEDTLS_LIB_DIR)/ssl_client.o \
	$(MBEDTLS_LIB_DIR)/ssl_cookie.o \
	$(GEN_DIR)/ssl_debug_helpers_generated.o \
	$(MBEDTLS_LIB_DIR)/ssl_msg.o \
	$(MBEDTLS_LIB_DIR)/ssl_ticket.o \
	$(MBEDTLS_LIB_DIR)/ssl_tls.o \
	$(MBEDTLS_LIB_DIR)/ssl_tls12_client.o \
	$(BUILTIN_DIR)/hmac_drbg.o \
	$(BUILTIN_DIR)/gcm.o \
	$(BUILTIN_DIR)/psa_crypto_aead.o \
	$(BUILTIN_DIR)/psa_crypto_cipher.o

mbedtls_lib_tls-$(CONFIG_$(PHASE_)MBEDTLS_TLS1_3) += \
	$(MBEDTLS_LIB_DIR)/ssl_tls13_client.o \
	$(MBEDTLS_LIB_DIR)/ssl_tls13_generic.o \
	$(MBEDTLS_LIB_DIR)/ssl_tls13_keys.o
