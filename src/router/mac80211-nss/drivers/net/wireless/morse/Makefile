# Comment/uncomment the following line to disable/enable debugging
DEBUG ?= y
# Add your debugging flag (or not) to CFLAGS
ifeq ($(DEBUG),y)
	DEBFLAGS = -O -g -DCPTCFG_MORSE_DEBUG -DDEBUG # "-O" is needed to expand inlines
else
	DEBFLAGS = -O2
endif

# Set 0 to a version number. This is done to match the Linux expectations
override MORSE_VERSION = "0-rel_mm8108_2_0_0_2026_Apr_21"

USING_CLANG := $(shell $(CC) -v 2>&1 | grep -c "clang version")

ccflags-$(CPTCFG_MORSE_USER_ACCESS) += "-DCPTCFG_MORSE_USER_ACCESS"
ccflags-y += $(DEBFLAGS) -Wall -Werror -g3
ccflags-y += -Wno-address-of-packed-member
ifeq ($(USING_CLANG), 0)
ccflags-y += -Wno-stringop-truncation -Wmaybe-uninitialized -Wno-missing-attributes
endif
ccflags-y += "-DMORSE_VERSION=$(MORSE_VERSION)"
ccflags-y += -I$(KERNEL_SRC)
ccflags-$(CPTCFG_MORSE_SDIO) += "-DCPTCFG_MORSE_SDIO"
ccflags-$(CPTCFG_MORSE_SPI) += "-DCPTCFG_MORSE_SPI"
ccflags-$(CPTCFG_MORSE_USB) += "-DCPTCFG_MORSE_USB"
ccflags-$(CPTCFG_MORSE_VENDOR_COMMAND) += "-DCPTCFG_MORSE_VENDOR_COMMAND"
ccflags-$(CPTCFG_MORSE_DEBUGFS) += "-DCPTCFG_MORSE_DEBUGFS"
ccflags-$(CPTCFG_MORSE_ENABLE_TEST_MODES) += "-DCPTCFG_MORSE_ENABLE_TEST_MODES"
ccflags-$(CPTCFG_MORSE_HW_TRACE) += "-DCPTCFG_MORSE_HW_TRACE"
ccflags-$(CPTCFG_MORSE_DEBUG_IRQ) += "-DCPTCFG_MORSE_DEBUG_IRQ"
ccflags-$(CPTCFG_MORSE_DEBUG_TXSTATUS) += "-DCPTCFG_MORSE_DEBUG_TXSTATUS"
ccflags-$(CPTCFG_MORSE_IPMON) += "-DCPTCFG_MORSE_IPMON"
ccflags-$(CPTCFG_MORSE_MONITOR) += "-DCPTCFG_MORSE_MONITOR"
ccflags-$(CPTCFG_MORSE_HW_BOOT_TIMEBASE) += "-DCPTCFG_MORSE_HW_BOOT_TIMEBASE"
ccflags-$(CPTCFG_MORSE_TRACE_LOG_MSG) += -D"CPTCFG_MORSE_TRACE_LOG_MSG"
ccflags-$(CPTCFG_MORSE_TRACE_BUS) += "-DCPTCFG_MORSE_TRACE_BUS"
ccflags-$(CPTCFG_MORSE_TRACE_HW_IRQ) += "-DCPTCFG_MORSE_TRACE_HW_IRQ"
ccflags-$(CPTCFG_MORSE_TRACE_PS) += "-DCPTCFG_MORSE_TRACE_PS"
ccflags-$(CPTCFG_MORSE_TRACE_PAGER_HW) += "-DCPTCFG_MORSE_TRACE_PAGER_HW"
ccflags-$(CPTCFG_MORSE_TRACE_PAGESET) += "-DCPTCFG_MORSE_TRACE_PAGESET"
ccflags-$(CPTCFG_MORSE_TRACE_RX) += "-DCPTCFG_MORSE_TRACE_RX"
ccflags-$(CPTCFG_MORSE_TRACE_HEADLESS) += "-DCPTCFG_MORSE_TRACE_HEADLESS"
ccflags-$(CPTCFG_MORSE_TRACE_SUSPEND) += "-DCPTCFG_MORSE_TRACE_SUSPEND"
ccflags-$(CONFIG_ANDROID) += "-DCONFIG_ANDROID"

ifneq ($(CPTCFG_BACKPORT_VERSION),)
# Convert a version string from "vX.Y.Z-stuff" into an integer for comparison with KERNEL_VERSION
ccflags-y += "-DMAC80211_BACKPORT_VERSION_CODE=$(shell echo "$(CPTCFG_BACKPORT_VERSION)" | \
		awk -F[v.-] '// {printf("%u", lshift($$2, 16) + lshift($$3, 8) + $$4)}')"
endif
ifneq ($(LINUX_BACKPORT_VERSION_CODE),)
#error 1
endif

CPTCFG_MORSE_COUNTRY ?= "AU"
ccflags-y += "-DCPTCFG_MORSE_COUNTRY=\"$(CPTCFG_MORSE_COUNTRY)\""

# Default debug_mask to MORSE_MSG_ERR
CPTCFG_MORSE_DEBUG_MASK ?= 8
ccflags-y += "-DCPTCFG_MORSE_DEBUG_MASK=$(CPTCFG_MORSE_DEBUG_MASK)"

CPTCFG_MORSE_SDIO_RESET_TIME ?= 400
ccflags-y += "-DCPTCFG_MORSE_SDIO_RESET_TIME=$(CPTCFG_MORSE_SDIO_RESET_TIME)"

# Default enable_ps to POWERSAVE_MODE_FULLY_ENABLED
CPTCFG_MORSE_POWERSAVE_MODE ?= 2
ccflags-y += "-DCPTCFG_MORSE_POWERSAVE_MODE=$(CPTCFG_MORSE_POWERSAVE_MODE)"

CPTCFG_MORSE_SDIO_ALIGNMENT ?= 2
ccflags-y += "-DCPTCFG_MORSE_SDIO_ALIGNMENT=$(CPTCFG_MORSE_SDIO_ALIGNMENT)"

# Default enable_wiphy to ENABLE_WIPHY
CPTCFG_MORSE_ENABLE_WIPHY ?= 0
ccflags-y += "-DCPTCFG_MORSE_ENABLE_WIPHY=$(CPTCFG_MORSE_ENABLE_WIPHY)"

# Default reattach_hw to REATACH_HW
CPTCFG_MORSE_REATTACH_HW ?= 0
ccflags-y += "-DCPTCFG_MORSE_REATTACH_HW=$(CPTCFG_MORSE_REATTACH_HW)"

# Default dhcpc_lease_update_script to DHCPC_LEASE_UPDATE_SCRIPT
CPTCFG_MORSE_DHCPC_LEASE_UPDATE_SCRIPT ?= "/morse/scripts/dhcpc_update.sh"
ccflags-y += "-DCPTCFG_MORSE_DHCPC_LEASE_UPDATE_SCRIPT=\"$(CONFIG_MORSE_DHCPC_LEASE_UPDATE_SCRIPT)\""

ifneq ($(CPTCFG_DISABLE_MORSE_FULLMAC),y)
	ccflags-y += "-DCPTCFG_MORSE_FULLMAC"
endif
ifneq ($(CPTCFG_DISABLE_MORSE_RC),y)
	ccflags-y += "-DCPTCFG_MORSE_RC"
ifeq ($(CONFIG_ANDROID),y)
	ccflags-y += "-I$(srctree)/$(src)/mmrc"
else
	ccflags-y += "-I$(src)/mmrc"
endif
endif

ifeq ($(CPTCFG_MORSE_DHCP_OFFLOAD),y)
	ccflags-y += "-DENABLE_DHCP_OFFLOAD_DEFAULT=1"
else
	ccflags-y += "-DENABLE_DHCP_OFFLOAD_DEFAULT=0"
endif

ifeq ($(CPTCFG_MORSE_ARP_OFFLOAD),y)
	ccflags-y += "-DENABLE_ARP_OFFLOAD_DEFAULT=1"
else
	ccflags-y += "-DENABLE_ARP_OFFLOAD_DEFAULT=0"
endif

ifeq ($(CPTCFG_MORSE_WATCHDOG_RESET_DEFAULT_DISABLED),y)
	ccflags-y += "-DENABLE_WATCHDOG_DEFAULT=0"
else
	ccflags-y += "-DENABLE_WATCHDOG_DEFAULT=1"
endif

ifeq ($(CPTCFG_MORSE_DISABLE_CHANNEL_SURVEY),y)
	ccflags-y += "-DENABLE_SURVEY_DEFAULT=0"
else
	ccflags-y += "-DENABLE_SURVEY_DEFAULT=1"
endif

ccflags_trace.o := -I$(src)
CFLAGS_trace.o := -I$(src)

ifeq ($(MORSE_TRACE_PATH),)
	MORSE_TRACE_PATH := .
endif

ifneq ($(MORSE_TRACE_PATH),)
	ccflags-y += -DMORSE_TRACE_PATH=$(MORSE_TRACE_PATH)
endif

obj-$(CPTCFG_WLAN_VENDOR_MORSE) += morse.o dot11ah/

morse-y = mac.o
morse-y += init.o
morse-y += skbq.o
morse-y += debug.o
morse-y += trace.o
morse-y += mm8108.o
morse-y += mm6108.o
morse-y += command.o
morse-y += hw.o
morse-y += beacon.o
morse-y += pageset.o
morse-y += pager_hw.o
morse-y += ps.o
morse-y += raw.o
morse-y += twt.o
morse-y += cac.o
morse-y += ndpprobe.o
morse-y += of.o
morse-y += firmware.o
morse-y += yaps.o
morse-y += yaps_hw.o
morse-y += watchdog.o
morse-y += event.o
morse-y += crc16_xmodem.o
morse-y += offload.o
morse-y += vendor_ie.o
morse-y += bus_test.o
morse-y += ocs.o
morse-y += mbssid.o
morse-y += mem_access.o
morse-y += mesh.o
morse-y += page_slicing.o
morse-y += pv1.o
morse-y += hw_scan.o
morse-y += coredump.o
morse-y += peer.o
morse-y += led.o
morse-y += bss_stats.o
morse-y += hw_beacon.o
morse-y += sysfs.o
morse-y += scan_result_cache.o
morse-$(CONFIG_PM) += wowlan.o
morse-$(CPTCFG_MORSE_MONITOR) += monitor.o
morse-$(CPTCFG_MORSE_SDIO) += sdio.o
morse-$(CPTCFG_MORSE_SPI) += spi.o
morse-$(CPTCFG_MORSE_USB) += usb.o
morse-$(CPTCFG_MORSE_VENDOR_COMMAND) += vendor.o
morse-$(CPTCFG_MORSE_USER_ACCESS) += uaccess.o
morse-$(CPTCFG_MORSE_HW_TRACE) += hw_trace.o
morse-$(CONFIG_ANDROID) += apf.o

ifneq ($(CPTCFG_DISABLE_MORSE_FULLMAC),y)
	morse-y += wiphy.o
endif
ifeq ($(CPTCFG_DISABLE_MORSE_RC),y)
	morse-y += minstrel_rc.o
else
	morse-y += mmrc/mmrc_osal.o
	morse-y += mmrc-submodule/src/core/mmrc.o
	morse-y += rc.o
	morse-y += mmrc_debugfs.o
endif

SRC := $(shell pwd)

all:
	$(MAKE) MORSE_VERSION=$(MORSE_VERSION) -C $(KERNEL_SRC) M=$(SRC)

modules_install:
	$(MAKE) MORSE_VERSION=$(MORSE_VERSION) -C $(KERNEL_SRC) M=$(SRC) modules_install

clean:
	rm -f  $(morse-y) *.o *~ core .depend .*.cmd *.ko *.mod.c
	rm -f Module.markers Module.symvers modules.order
	rm -rf .tmp_versions Modules.symvers
	make -C ./dot11ah clean
