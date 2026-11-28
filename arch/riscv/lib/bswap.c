// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * libgcc replacement - byte swap
 */

#include <linux/types.h>
#include <linux/byteorder/swab.h>

/**
 * __bswapsi2() - reverse the byte order of a 32-bit value
 *
 * @x:		value to swap
 * Return:	value with the byte order reversed
 */
u32 __bswapsi2(u32 x)
{
	return ___swab32(x);
}

/**
 * __bswapdi2() - reverse the byte order of a 64-bit value
 *
 * @x:		value to swap
 * Return:	value with the byte order reversed
 */
u64 __bswapdi2(u64 x)
{
	return ___swab64(x);
}
