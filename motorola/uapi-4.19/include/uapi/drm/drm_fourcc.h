/* SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note */
#ifndef _DRM_FOURCC_COMPAT_H_
#define _DRM_FOURCC_COMPAT_H_

#include_next <drm/drm_fourcc.h>

/* In 5.15 these are in display/drm/sde_drm.h */
#define DRM_FORMAT_MOD_QCOM_DX	fourcc_mod_code(QCOM, 0x2)
#define DRM_FORMAT_MOD_QCOM_TIGHT	fourcc_mod_code(QCOM, 0x4)
#define DRM_FORMAT_MOD_QCOM_TILE	fourcc_mod_code(QCOM, 0x8)

#endif
