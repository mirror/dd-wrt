# SPDX-License-Identifier: GPL-2.0
# Makefile for Linux PCS drivers

obj-$(CONFIG_FWNODE_PCS)	+= pcs.o
pcs_xpcs-$(CONFIG_PCS_XPCS)	:= pcs-xpcs.o pcs-xpcs-plat.o \
				   pcs-xpcs-nxp.o pcs-xpcs-wx.o

obj-$(CONFIG_PCS_XPCS)		+= pcs_xpcs.o
obj-$(CONFIG_PCS_LYNX)		+= pcs-lynx.o
obj-$(CONFIG_PCS_MTK_LYNXI)	+= pcs-mtk-lynxi.o
obj-$(CONFIG_PCS_RTL_OTTO)	+= pcs-rtl-otto.o
pcs-rtl-otto-y := pcs-rtl-otto-core.o pcs-rtl-otto-rtl83xx.o \
                 pcs-rtl-otto-rtl93xx.o pcs-rtl-otto-rtl930x.o \
                 pcs-rtl-otto-rtl931x.o
obj-$(CONFIG_PCS_RZN1_MIIC)	+= pcs-rzn1-miic.o
obj-$(CONFIG_PCS_MTK_USXGMII)	+= pcs-mtk-usxgmii.o
