ifeq ($(CONFIG_ARM64), y)
EXTRA_CFLAGS += -Wno-unused-function -Wno-unused-variable -DWEAK=
ccflags-y := -Wno-unused-function -Wno-unused-variable  -DWEAK=
ccflags-m := -Wno-unused-function -Wno-unused-variable  -DWEAK=
else
EXTRA_CFLAGS += -Wno-unused-function -Wno-unused-variable  -DWEAK=__weak
ccflags-y := -Wno-unused-function -Wno-unused-variable  -DWEAK=__weak
ccflags-m := -Wno-unused-function -Wno-unused-variable  -DWEAK=__weak
endif


# SPDX-License-Identifier: GPL-2.0
obj-$(CPTCFG_MAC80211) += mac80211.o

# mac80211 objects
mac80211-y := \
	main.o status.o \
	driver-ops.o \
	sta_info.o \
	wep.o \
	aead_api.o \
	wpa.o \
	scan.o offchannel.o \
	ht.o agg-tx.o agg-rx.o \
	vht.o \
	he.o \
	s1g.o \
	ibss.o \
	iface.o \
	link.o \
	rate.o \
	michael.o \
	tkip.o \
	aes_cmac.o \
	aes_gmac.o \
	fils_aead.o \
	cfg.o \
	ethtool.o \
	rx.o \
	spectmgmt.o \
	tx.o \
	key.o \
	util.o \
	wme.o \
	chan.o \
	trace.o mlme.o \
	tdls.o \
	ocb.o \
	airtime.o \
	eht.o

mac80211-$(CPTCFG_MAC80211_LEDS) += led.o
mac80211-$(CPTCFG_MAC80211_DEBUGFS) += \
	debugfs.o \
	debugfs_sta.o \
	debugfs_netdev.o \
	debugfs_key.o

mac80211-$(CPTCFG_MAC80211_MESH) += \
	mesh.o \
	mesh_pathtbl.o \
	mesh_plink.o \
	mesh_hwmp.o \
	mesh_sync.o \
	mesh_ps.o

mac80211-$(CONFIG_PM) += pm.o

mac80211-y += ../wireless/core.o ../wireless/sysfs.o ../wireless/radiotap.o ../wireless/util.o ../wireless/reg.o ../wireless/scan.o ../wireless/nl80211.o
mac80211-y += ../wireless/mlme.o ../wireless/ibss.o ../wireless/sme.o ../wireless/chan.o ../wireless/ethtool.o ../wireless/mesh.o ../wireless/ap.o ../wireless/ocb.o
mac80211-y += ../wireless/pmsr.o
mac80211-$(CONFIG_OF) += ../wireless/of.o
mac80211-$(CPTCFG_CFG80211_DEBUGFS) += ../wireless/debugfs.o
mac80211-$(CPTCFG_CFG80211_WEXT) += ../wireless/wext-compat.o ../wireless/wext-sme.o

CFLAGS_trace.o := -I$(src)

rc80211_minstrel-y := \
	rc80211_minstrel_ht.o

rc80211_minstrel-$(CPTCFG_MAC80211_DEBUGFS) += \
	rc80211_minstrel_ht_debugfs.o

mac80211-$(CPTCFG_MAC80211_RC_MINSTREL) += $(rc80211_minstrel-y)

#ccflags-y += -DDEBUG
