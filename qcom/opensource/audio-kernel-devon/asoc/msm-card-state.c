// SPDX-License-Identifier: GPL-2.0-only
/*
 * State of the sound card in /proc/asound/cardN/state. 4.19 had it in
 * sound/core/init.c and 5.15 does not.
 */
#include <linux/poll.h>
#include <linux/uaccess.h>
#include <linux/wait.h>
#include <asoc/audio-compat-419.h>

static bool card_offline;
static atomic_t card_changed;
static DECLARE_WAIT_QUEUE_HEAD(card_state_wait);

static ssize_t msm_card_state_read(struct snd_info_entry *entry,
				   void *file_private_data, struct file *file,
				   char __user *buf, size_t count, loff_t pos)
{
	char buffer[16];
	int len;

	len = scnprintf(buffer, sizeof(buffer), "%s\n",
			smp_load_acquire(&card_offline) ? "OFFLINE" : "ONLINE");
	return simple_read_from_buffer(buf, count, &pos, buffer, len);
}

static __poll_t msm_card_state_poll(struct snd_info_entry *entry,
				    void *private_data, struct file *file,
				    poll_table *wait)
{
	poll_wait(file, &card_state_wait, wait);
	return atomic_xchg(&card_changed, 0) ?
		EPOLLIN | EPOLLPRI | EPOLLRDNORM : 0;
}

static const struct snd_info_entry_ops msm_card_state_ops = {
	.read = msm_card_state_read,
	.poll = msm_card_state_poll,
};

int msm_card_state_add(struct snd_card *card)
{
	struct snd_info_entry *entry;

	entry = snd_info_create_card_entry(card, "state", card->proc_root);
	if (!entry)
		return -ENOMEM;
	entry->size = 16;
	entry->content = SNDRV_INFO_CONTENT_DATA;
	entry->c.ops = &msm_card_state_ops;
	/* freed with the card */
	return snd_info_register(entry);
}

void snd_soc_card_change_online_state(struct snd_soc_card *soc_card, int online)
{
	if (!soc_card || !soc_card->snd_card)
		return;

	dev_dbg(soc_card->dev, "state change %d -> %d\n", !card_offline, online);
	smp_store_release(&card_offline, !online);
	atomic_set(&card_changed, 1);
	wake_up_interruptible(&card_state_wait);
}
