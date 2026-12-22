/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _MSM_DAI_AIF_H
#define _MSM_DAI_AIF_H

#include <linux/string.h>
#include <sound/soc.h>

/*
 * 4.19 kept the AIF widget of a stream in snd_soc_pcm_stream.aif_name, a field
 * that 5.15 does not have; each driver carries a table instead.
 */
struct msm_dai_aif {
	const char *stream_name;
	const char *aif_name;
};

static inline const char *msm_dai_find_aif(const struct msm_dai_aif *aif,
					   int num,
					   const struct snd_soc_pcm_stream *s)
{
	int i;

	if (!s->stream_name)
		return NULL;
	for (i = 0; i < num; i++)
		if (!strcmp(aif[i].stream_name, s->stream_name))
			return aif[i].aif_name;
	return NULL;
}

#endif
