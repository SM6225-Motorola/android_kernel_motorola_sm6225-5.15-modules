/* SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note */
#ifndef _SDE_DRM_COMPAT_H_
#define _SDE_DRM_COMPAT_H_

#include <stdint.h>
#include <linux/types.h>

/* The 4.19 header used int64_t, which the display HAL prints with PRId64 */
#define __s64 int64_t
#include <display/drm/sde_drm.h>
#undef __s64

#endif
