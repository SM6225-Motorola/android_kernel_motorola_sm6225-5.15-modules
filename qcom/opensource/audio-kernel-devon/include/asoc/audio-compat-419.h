/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Definitions that the 4.19 sound core had and the 5.15 one does not. They are
 * kept here because only this techpack uses them.
 */
#ifndef _AUDIO_COMPAT_419_H
#define _AUDIO_COMPAT_419_H

#include <linux/i2c.h>
#include <linux/of_platform.h>
#include <sound/hwdep.h>
#include <sound/info.h>
#include <sound/jack.h>
#include <sound/soc.h>
#include <sound/soc-dapm.h>

/* Jack types; sound/jack.h does not use these bits */
#define SND_JACK_OC_HPHL	0x0040
#define SND_JACK_OC_HPHR	0x0080
#define SND_JACK_UNSUPPORTED	0x0100

/* Interfaces of the hwdep devices, numbered after the last one as in 4.19 */
#define SNDRV_HWDEP_IFACE_AUDIO_BE	(SNDRV_HWDEP_IFACE_LAST + 1)
#define SNDRV_HWDEP_IFACE_AUDIO_CODEC	(SNDRV_HWDEP_IFACE_LAST + 2)

#define SND_SOC_DAPM_MICBIAS_E(wname, wreg, wshift, winvert, wevent, wflags) \
{	.id = snd_soc_dapm_micbias, .name = wname, \
	SND_SOC_DAPM_INIT_REG_VAL(wreg, wshift, winvert), \
	.kcontrol_news = NULL, .num_kcontrols = 0, \
	.event = wevent, .event_flags = wflags}

static inline struct snd_info_entry *
snd_info_create_subdir(struct module *mod, const char *name,
		       struct snd_info_entry *parent)
{
	struct snd_info_entry *entry;

	entry = snd_info_create_module_entry(mod, name, parent);
	if (!entry)
		return NULL;
	entry->mode = S_IFDIR | 0555;
	if (snd_info_register(entry) < 0) {
		snd_info_free_entry(entry);
		return NULL;
	}
	return entry;
}

/* Component of a platform or I2C codec; locked: the caller has client_mutex */
static inline struct snd_soc_component *
audio_find_component(struct device_node *np, bool locked)
{
	struct snd_soc_component *component;
	struct platform_device *pdev;
	struct i2c_client *client;
	struct device *dev;

	pdev = of_find_device_by_node(np);
	if (pdev) {
		dev = &pdev->dev;
	} else {
		client = of_find_i2c_device_by_node(np);
		if (!client)
			return NULL;
		dev = &client->dev;
	}
	component = locked ? snd_soc_lookup_component_nolocked(dev, NULL) :
			     snd_soc_lookup_component(dev, NULL);
	put_device(dev);
	return component;
}

/* /proc/asound/cardN/state, which the audio HAL watches to follow the SSR */
int msm_card_state_add(struct snd_card *card);
void snd_soc_card_change_online_state(struct snd_soc_card *soc_card,
				      int online);

#endif
