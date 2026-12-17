obj-y+=prepare
obj-$(CONFIG_PROFILING) += zlib libunwind perf
obj-$(CONFIG_OMCPROXY) += omcproxy
obj-$(CONFIG_NVRAM) += nvram
obj-$(CONFIG_WIRELESS_TOOLS) += wireless-tools
obj-$(CONFIG_SHARED) += libutils
obj-$(CONFIG_SHARED) += shared
obj-$(CONFIG_LIBNET) += libnet
obj-$(CONFIG_IRQBALANCE) += ncurses irqbalance
obj-$(CONFIG_OPENSSL) += libucontext openssl openssl-shared openssl-apps eccert
obj-$(CONFIG_MATRIXSSL) += matrixssl
obj-$(CONFIG_CTORRENT) += ctorrent
obj-$(CONFIG_SFTPSERVER) += sftp-server
obj-$(CONFIG_QTN) += qtn
obj-$(CONFIG_IOZONE) += iozone
obj-$(CONFIG_SWCONFIG) += libnltiny swconfig
obj-$(CONFIG_ATH9K) += libnltiny fft_eval
obj-$(CONFIG_RC) += rc services 
obj-$(CONFIG_LIBBCM) += libbcm
obj-$(CONFIG_WWW) += www
obj-$(CONFIG_GLIBC) += lib.$(ARCH)$(ARCHEXT)
obj-$(CONFIG_UCLIBC) += lib.$(ARCH)$(ARCHEXT)
obj-$(CONFIG_BRIDGE) += brctl
obj-$(CONFIG_RFLOW) += libpcap rflow
obj-$(CONFIG_DROPBEAR_SSHD) += dropbear
obj-$(CONFIG_DHCPFORWARD) += dhcpforwarder
obj-$(CONFIG_BUSYBOX) += busybox
#obj-$(CONFIG_TELNET) += telnetd
obj-$(CONFIG_DNSSEC)  += zlib pcre gmp nettle
obj-$(CONFIG_DNSMASQ) += dnsmasq
obj-$(CONFIG_DNSCRYPT) += libsodium dnscrypt
obj-$(CONFIG_ETHTOOL) += libmnl ethtool
obj-$(CONFIG_MOXA) += moxa
obj-$(CONFIG_DANTE) += libtirpc dante
ifeq ($(CONFIG_IPV6),y)
obj-$(CONFIG_IPTABLES) += iptables-new
else
obj-$(CONFIG_IPTABLES) += iptables
endif
ifeq ($(KERNELVERSION),6.1-nss)
#obj-$(CONFIG_IPV6) += nat46
obj-y += portscan
CONFIG_PORTSCAN=y
endif
ifeq ($(KERNELVERSION),6.1)
obj-$(CONFIG_IPV6) += nat46
obj-y += portscan
CONFIG_PORTSCAN=y
endif
ifeq ($(KERNELVERSION),6.6)
obj-$(CONFIG_IPV6) += nat46
obj-y += portscan
CONFIG_PORTSCAN=y
endif
ifeq ($(KERNELVERSION),6.12)
obj-$(CONFIG_IPV6) += nat46
obj-y += portscan
CONFIG_PORTSCAN=y
endif
ifeq ($(KERNELVERSION),6.12-nss)
obj-$(CONFIG_IPV6) += nat46
obj-y += portscan
CONFIG_PORTSCAN=y
endif
ifeq ($(KERNELVERSION),6.6-nss)
#obj-$(CONFIG_IPV6) += nat46
obj-y += portscan
CONFIG_PORTSCAN=y
endif
ifeq ($(KERNELVERSION),4.14)
obj-$(CONFIG_IPV6) += nat46
obj-y += portscan
CONFIG_NFTABLES=n
CONFIG_OPENNDS=n
CONFIG_PORTSCAN=y
endif
ifeq ($(KERNELVERSION),4.9)
obj-$(CONFIG_IPV6) += nat46
obj-y += portscan
CONFIG_PORTSCAN=y
CONFIG_NFTABLES=n
CONFIG_OPENNDS=n
endif
ifeq ($(KERNELVERSION),4.4)
obj-y += portscan
CONFIG_PORTSCAN=y
CONFIG_NFTABLES=n
CONFIG_OPENNDS=n
endif
ifeq ($(KERNELVERSION),3.18)
obj-y += portscan
CONFIG_PORTSCAN=y
CONFIG_NFTABLES=n
CONFIG_OPENNDS=n
endif
ifeq ($(KERNELVERSION),3.10)
obj-y += portscan
CONFIG_PORTSCAN=y
CONFIG_NFTABLES=n
CONFIG_OPENNDS=n
endif
ifeq ($(KERNELVERSION),3.2)
obj-y += portscan
CONFIG_PORTSCAN=y
CONFIG_NFTABLES=n
CONFIG_OPENNDS=n
endif
ifeq ($(KERNELVERSION),3.5)
obj-y += portscan
CONFIG_PORTSCAN=y
CONFIG_NFTABLES=n
CONFIG_OPENNDS=n
endif

#ifneq ($(CONFIG_MIMALLOC),y)
#ifneq ($(CONFIG_MIMALLOC_SECURE),y)
ifeq ($(ARCH),mips)
ifeq ($(CONFIG_FREERADIUS),y)
#CONFIG_JEMALLOC=y
#COPTS+=-DHAVE_JEMALLOC=y
endif
ifeq ($(CONFIG_REALTEK),y)
#CONFIG_JEMALLOC=y
#COPTS+=-DHAVE_JEMALLOC=y
endif
ifeq ($(CONFIG_TOR),y)
#CONFIG_JEMALLOC=y
#COPTS+=-DHAVE_JEMALLOC=y
endif
endif
ifeq ($(ARCH),mipsel)
ifeq ($(CONFIG_FREERADIUS),y)
ifeq ($(CONFIG_BCMMODERN),y)
ifeq ($(CONFIG_80211AC),y)
#CONFIG_JEMALLOC=y
#COPTS+=-DHAVE_JEMALLOC=y
endif
endif
endif
ifeq ($(CONFIG_TOR),y)
ifeq ($(CONFIG_BCMMODERN),y)
ifeq ($(CONFIG_80211AC),y)
#CONFIG_JEMALLOC=y
#COPTS+=-DHAVE_JEMALLOC=y
endif
endif
endif
endif
#endif
#endif
ifeq ($(ARCH),arm)
#CONFIG_JEMALLOC=y
#COPTS+=-DHAVE_JEMALLOC=y
endif
ifeq ($(ARCH),aarch64)
#CONFIG_JEMALLOC=y
#COPTS+=-DHAVE_JEMALLOC=y
endif
ifeq ($(ARCHITECTURE),northstar)
#CONFIG_JEMALLOC=y
#COPTS+=-DHAVE_JEMALLOC=y
endif
ifeq ($(ARCH),mips64)
#CONFIG_JEMALLOC=y
#COPTS+=-DHAVE_JEMALLOC=y
endif
ifeq ($(ARCH),i386)
#CONFIG_JEMALLOC=y
#COPTS+=-DHAVE_JEMALLOC=y
endif
ifeq ($(ARCH),x86_64)
#CONFIG_JEMALLOC=y
#COPTS+=-DHAVE_JEMALLOC=y
endif


obj-$(CONFIG_LIBIPT) += iptables-ipt
obj-$(CONFIG_IPSEC) += ipsec
#obj-$(CONFIG_LIBPCAP) += libpcap
obj-$(CONFIG_WIVIZ) += wiviz2
ifeq ($(CONFIG_OPENSSL),y)
obj-$(CONFIG_TCPDUMP) += libpcap tcpdump
endif
obj-$(CONFIG_KISMETDRONE) += kismet-devel
obj-$(CONFIG_NETSTATNAT) += netstatnat
obj-$(CONFIG_SES) += ses
obj-$(CONFIG_WPA_SUPPLICANT) += wpa_supplicant
obj-$(CONFIG_HOSTAPD) += hostapd
#obj-$(CONFIG_NETCONF) += netconf
obj-$(CONFIG_NTP) += ntpclient
obj-$(CONFIG_HTPDATE) += htpdate
obj-$(CONFIG_IPVS) += libnltiny ipvsadm
obj-$(CONFIG_PPP) += ppp
# AhMan March 19 2005
obj-$(CONFIG_PPPOE) += pppoe
#obj-$(CONFIG_UDHCPD) += udhcpd
obj-$(CONFIG_UDHCPC) += udhcpd
obj-$(CONFIG_UPNP) += upnp
ifneq ($(KERNELVERSION),6.6-nss)
ifneq ($(KERNELVERSION),6.1-nss)
ifneq ($(KERNELVERSION),6.1)
ifneq ($(KERNELVERSION),6.6)
ifneq ($(KERNELVERSION),6.12)
ifneq ($(KERNELVERSION),6.12-nss)
ifneq ($(ARCHITECTURE),broadcom)
ifneq ($(CONFIG_ATH5K_AHB),y)
obj-$(CONFIG_MADWIFI) += madwifi relayd
endif
else
obj-$(CONFIG_MADWIFI) += madwifi
endif
else
obj-$(CONFIG_MADWIFI) += relayd
endif
else
obj-$(CONFIG_MADWIFI) += relayd
endif
else
obj-$(CONFIG_MADWIFI) += relayd
endif
else
obj-$(CONFIG_MADWIFI) += relayd
endif
else
obj-$(CONFIG_MADWIFI) += relayd
endif
else
obj-$(CONFIG_MADWIFI) += relayd
endif
obj-$(CONFIG_ETC) += etc
#obj-$(CONFIG_VLAN) += vlan
obj-$(CONFIG_VLAN_FILTERING) += bridge
obj-$(CONFIG_IPROUTE2) += iproute2
ifneq ($(CONFIG_NFTABLES),y)
obj-$(CONFIG_EBTABLES) += ebtables
endif
obj-$(CONFIG_SSTP) += libevent sstp-client
obj-$(CONFIG_PPTPD) += pptpd
obj-$(CONFIG_PIPSEC) += pipsec
obj-$(CONFIG_FROTTLE) += frottle
obj-$(CONFIG_WOL) += wol
ifeq ($(CONFIG_FREERADIUS),y)
obj-$(CONFIG_SNMP) += snmp
endif
ifeq ($(CONFIG_ASTERISK),y)
obj-$(CONFIG_SNMP) += snmp
endif
ifeq ($(CONFIG_AIRCRACK),y)
obj-$(CONFIG_SNMP) += snmp
endif
ifeq ($(CONFIG_POUND),y)
obj-$(CONFIG_SNMP) += snmp
endif
ifeq ($(CONFIG_IPETH),y)
obj-$(CONFIG_SNMP) += snmp
endif
ifeq ($(CONFIG_VPNC),y)
obj-$(CONFIG_SNMP) += snmp
endif
ifeq ($(CONFIG_TOR),y)
obj-$(CONFIG_SNMP) += snmp
endif
ifeq ($(CONFIG_UBNTM),y)
obj-$(CONFIG_SNMP) += snmp
endif
ifeq ($(CONFIG_XSCALE),y)
obj-$(CONFIG_SNMP) += snmp
endif
ifeq ($(CONFIG_IPV6),y)
obj-$(CONFIG_RADVD) += radvd aiccu
endif
obj-$(CONFIG_L2TPV3TUN) += l2tpv3tun
#obj-$(CONFIG_SPUTNIK_APD) += sputnik

#obj-$(CONFIG_ADM6996) += adm6996
##################################################################
CONFIG_OTHERS=y
#obj-$(CONFIG_ADM6996) += adm6996
obj-$(CONFIG_L2TP) += xl2tpd

obj-$(CONFIG_CHILLISPOT) += chillispot
obj-$(CONFIG_PARPROUTED) += parprouted
obj-$(CONFIG_HEARTBEAT) += bpalogin
obj-$(CONFIG_TFTPD) += tftpd
obj-$(CONFIG_CRON) += cron
obj-$(CONFIG_PPTP) += pptp-client
obj-$(CONFIG_PPPD) += pppd
obj-$(CONFIG_ZEBRA) += zebra
obj-$(CONFIG_BIRD) += bird
obj-$(CONFIG_DDNS) += inadyn
obj-$(CONFIG_OTHERS) += others
obj-$(CONFIG_EOU) += eou
#obj-$(CONFIG_OPENSER) += openser
#obj-$(CONFIG_MILKFISH) += milkfish
obj-$(CONFIG_MC) += libffi zlib glib20 unrar ncurses mc util-linux pcre2
obj-$(CONFIG_NOCAT) += libmicrohttpd json-c nodogsplash
obj-$(CONFIG_OPENNDS) += libmnl libnftnl nftables libmicrohttpd sed opennds
obj-$(CONFIG_NFTABLES) += libmnl libnftnl nftables
obj-$(CONFIG_SED) += sed

obj-$(CONFIG_POWERTOP) += pciutils ncurses powertop
#obj-$(CONFIG_RTPPROXY) += rtpproxy
obj-$(CONFIG_ZABBIX) += pcre2 zabbix
obj-$(CONFIG_SAMBA) += samba
ifneq ($(CONFIG_SAMBA4),y)
ifneq ($(CONFIG_SMBD),y)
obj-$(CONFIG_SAMBA3) += samba3
endif
endif
obj-$(CONFIG_SMBD) += libnl smbd jansson wsdd2
ifneq ($(CONFIG_SMBD),y)
obj-$(CONFIG_SAMBA4) += zlib gmp nettle gnutls samba4
obj-$(CONFIG_SAMBA3) += jansson
obj-$(CONFIG_SAMBA4) += jansson
endif
obj-$(CONFIG_MINIDLNA) += jansson
ifeq ($(CONFIG_LEGACY_KERNEL),y)
obj-$(CONFIG_NTFS3G) += ntfs-3g
else
ifeq ($(CONFIG_NTFS3),y)
ifneq ($(KERNELVERSION),6.6-nss)
ifneq ($(KERNELVERSION),6.1-nss)
ifneq ($(KERNELVERSION),6.1)
ifneq ($(KERNELVERSION),6.6)
ifneq ($(KERNELVERSION),6.12)
ifneq ($(KERNELVERSION),6.12-nss)
obj-$(CONFIG_NTFS3G) += ntfs3 ntfs-3g
else
obj-$(CONFIG_NTFS3G) += ntfs-3g
endif
else
obj-$(CONFIG_NTFS3G) += ntfs-3g
endif
else
obj-$(CONFIG_NTFS3G) += ntfs-3g
endif
else
obj-$(CONFIG_NTFS3G) += ntfs-3g
endif
else
obj-$(CONFIG_NTFS3G) += ntfs-3g
endif
else
obj-$(CONFIG_NTFS3G) += ntfs-3g
endif

else
obj-$(CONFIG_NTFS3G) += antfs ntfs-3g
endif
endif
obj-$(CONFIG_SPEEDTEST_CLI) += bearssl curl-bearssl speedtest-cli
obj-$(CONFIG_RADAUTH) += radauth
ifneq ($(CONFIG_FONERA),y)
ifneq ($(CONFIG_XSCALE),y)
obj-$(CONFIG_MMC) += mmc
else
obj-$(CONFIG_MMC) += mmc-ixp4xx
endif
else
obj-$(CONFIG_MMC) += mmc-fonera
endif
obj-$(CONFIG_ZEROIP) += shat
#obj-$(CONFIG_KAID) += kaid
obj-$(CONFIG_ROBOCFG) += robocfg
obj-$(CONFIG_MULTICAST) += igmp-proxy
obj-$(CONFIG_UDPXY) += udpxy
obj-$(CONFIG_SKYTRON) += skytron
ifeq ($(KERNELVERSION),6.1)
obj-$(CONFIG_OPENVPN) += libnl openvpn-dco
endif
ifeq ($(KERNELVERSION),6.1-nss)
obj-$(CONFIG_OPENVPN) += libnl openvpn-dco
endif
ifeq ($(KERNELVERSION),6.6-nss)
obj-$(CONFIG_OPENVPN) += libnl openvpn-dco
endif
ifeq ($(KERNELVERSION),6.6)
obj-$(CONFIG_OPENVPN) += libnl openvpn-dco
endif
ifeq ($(KERNELVERSION),6.12)
obj-$(CONFIG_OPENVPN) += libnl openvpn-dco
endif
ifeq ($(KERNELVERSION),6.12-nss)
obj-$(CONFIG_OPENVPN) += libnl openvpn-dco
endif
ifeq ($(KERNELVERSION),4.9)
obj-$(CONFIG_OPENVPN) += libnl openvpn-dco
endif
ifeq ($(KERNELVERSION),4.14)
obj-$(CONFIG_OPENVPN) += libnl openvpn-dco
endif
ifeq ($(KERNELVERSION),4.4)
obj-$(CONFIG_OPENVPN) += libnl openvpn-dco
endif
ifneq ($(CONFIG_MUSL),y)
obj-$(CONFIG_OPENVPN) += lzo openvpn
else
obj-$(CONFIG_OPENVPN) += lzo openvpn bearssl speedtest-cli
endif
obj-$(CONFIG_OLSRD) += olsrd
ifeq ($(KERNELVERSION),6.1)
obj-$(CONFIG_BATMANADV) += batman-adv
endif
ifeq ($(KERNELVERSION),6.1-nss)
obj-$(CONFIG_BATMANADV) += batman-adv
endif
ifeq ($(KERNELVERSION),6.6-nss)
obj-$(CONFIG_BATMANADV) += batman-adv
endif
ifeq ($(KERNELVERSION),6.6)
obj-$(CONFIG_BATMANADV) += batman-adv
endif
ifeq ($(KERNELVERSION),6.12)
obj-$(CONFIG_BATMANADV) += batman-adv
endif
ifeq ($(KERNELVERSION),6.12-nss)
obj-$(CONFIG_BATMANADV) += batman-adv
endif
ifeq ($(KERNELVERSION),4.14)
obj-$(CONFIG_BATMANADV) += batman-adv
endif
ifeq ($(KERNELVERSION),4.9)
obj-$(CONFIG_BATMANADV) += batman-adv
endif
obj-$(CONFIG_FDISK) += fdisk
ifneq ($(CONFIG_MADWIFI),y)
ifneq ($(CONFIG_MADWIFI_MIMO),y)
ifneq ($(CONFIG_RT2880),y)
ifneq ($(CONFIG_RT61),y)
obj-$(CONFIG_NAS) += nas
obj-$(CONFIG_WLCONF) += wlconf
endif
endif
endif
endif
obj-$(CONFIG_UTILS) += utils
obj-$(CONFIG_MTR) += mtr
obj-$(CONFIG_PCIUTILS) += pciutils
obj-$(CONFIG_E2FSPROGS) += util-linux lzo e2fsprogs
obj-$(CONFIG_XFSPROGS) += ncurses util-linux liburcu xfsprogs 
obj-$(CONFIG_BTRFSPROGS) += ncurses util-linux zstd e2fsprogs btrfsprogs
obj-$(CONFIG_HTTPREDIRECT) += http-redirect
obj-$(CONFIG_SMTPREDIRECT) += smtp-redirect
#obj-$(CONFIG_SPUTNIK_APD) += sputnik
obj-$(CONFIG_OVERCLOCKING) += overclocking
obj-$(CONFIG_PROXYWATCHDOG) += proxywatchdog
obj-$(CONFIG_JFFS2) += jffs2
obj-$(CONFIG_LANGUAGE) += language
obj-$(CONFIG_NETWORKSETTINGS) += networksettings
obj-$(CONFIG_ROUTERSTYLE) += routerstyle
obj-$(CONFIG_SCHEDULER) += scheduler
obj-$(CONFIG_SYSLOG) += syslog
obj-$(CONFIG_TELNET) += telnet
obj-$(CONFIG_WDSWATCHDOG) += wdswatchdog
obj-$(CONFIG_IPV6) += ipv6 dhcpv6
obj-$(CONFIG_CONNTRACK) += conntrack
obj-y += radiooff
obj-$(CONFIG_PHP) += libffi zlib libzip libgd libpng libxml2 libmcrypt curl glib20 sqlite php8 zlib
obj-$(CONFIG_NCURSES) += ncurses
obj-$(CONFIG_IFTOP) += libpcap iftop
obj-$(CONFIG_IPTRAF) += iptraf
obj-$(CONFIG_WIFIDOG) += wifidog
obj-$(CONFIG_HWMON) += hwmon
#obj-$(CONFIG_RSTATS) += rstats
obj-$(CONFIG_STABRIDGE) += stabridge
obj-$(CONFIG_EOP_TUNNEL) += eop-tunnel
ifeq ($(CONFIG_OPENSSL),y)
obj-$(CONFIG_AIRCRACK) += libnltiny aircrack-ng pcre zlib
endif
obj-$(CONFIG_MOXA) += moxa
obj-$(CONFIG_BONDING) += ifenslave
obj-$(CONFIG_NSTX) += nstx
obj-$(CONFIG_SQUID) += squid
obj-$(CONFIG_IPERF) += iperf
obj-$(CONFIG_NTPD) += ntpd
obj-$(CONFIG_CHRONY) += chrony
obj-$(CONFIG_GPSD) += ncurses gpsd
obj-$(CONFIG_PHP5) += libffi zlib glib20 php8
obj-$(CONFIG_FREERADIUS) += libpcap libtalloc freeradius3
#obj-$(CONFIG_FREERADIUS3) += talloc freeradius3
#obj-$(CONFIG_EAD) += ead

obj-$(CONFIG_SCDP) += scdp
obj-$(CONFIG_SES) += ses
obj-$(CONFIG_PRINTER_SERVER) += ippd
obj-$(CONFIG_FTP) += proftpd jansson
obj-$(CONFIG_PCMCIA) += pcmcia 
obj-$(CONFIG_PCMCIA) += microcom
obj-$(CONFIG_PCMCIA) += gcom
obj-$(CONFIG_PCMCIA) += nvtlstatus 
obj-$(CONFIG_PCMCIA) += setserial
obj-$(CONFIG_COMGT) += comgt
obj-$(CONFIG_MEDIASERVER) += mediaserver
obj-$(CONFIG_FRR) += libcares ncurses pcre2 libyang readline json-c protobuf-c frr libcap
obj-$(CONFIG_QUAGGA) += ncurses readline quagga
obj-$(CONFIG_VPNC) += vpnc
obj-$(CONFIG_STUCK) += stuck_beacon
obj-$(CONFIG_GPSI) += gpsi
obj-$(CONFIG_BMON) += bmon
obj-$(CONFIG_SERCD) += sercd
obj-$(CONFIG_SER2NET) += ser2net
obj-$(CONFIG_STRACE) += libunwind strace
obj-$(CONFIG_RT3062) += rt3062
obj-$(CONFIG_RT2860) += rt2860
obj-$(CONFIG_P910ND) += p910nd
obj-$(CONFIG_DRIVER_WIRED) += libnfnetlink libnetfilter_log
ifneq ($(CONFIG_OPENSSL),y)
obj-$(CONFIG_WPA3) += wolfssl
endif
obj-$(CONFIG_WOLFSSL) += wolfssl eccert
obj-$(CONFIG_WOLFSSLMIN) += eccert
obj-$(CONFIG_HOSTAPD2) += hostapd2
ifeq ($(KERNELVERSION),6.1)
obj-$(CONFIG_HOSTAPD2) += json-c libubox json-c ubus libnltiny usteer
endif
ifeq ($(KERNELVERSION),6.1-nss)
obj-$(CONFIG_HOSTAPD2) += json-c libubox json-c ubus libnltiny usteer
endif
ifeq ($(KERNELVERSION),6.6-nss)
obj-$(CONFIG_HOSTAPD2) += json-c libubox json-c ubus libnltiny usteer
endif
ifeq ($(KERNELVERSION),6.6)
obj-$(CONFIG_HOSTAPD2) += json-c libubox json-c ubus libnltiny usteer
endif
ifeq ($(KERNELVERSION),6.12)
obj-$(CONFIG_HOSTAPD2) += json-c libubox json-c ubus libnltiny usteer
endif
ifeq ($(KERNELVERSION),6.12-nss)
obj-$(CONFIG_HOSTAPD2) += json-c libubox json-c ubus libnltiny usteer
endif

obj-$(CONFIG_USTEER) += json-c libubox json-c ubus libnltiny usteer
obj-$(CONFIG_DAWN) += json-c libubox json-c ubus libnltiny dawn
obj-$(CONFIG_WPA3) += json-c libubox json-c ubus libnltiny usteer
obj-$(CONFIG_WPA_SUPPLICANT2) += wpa_supplicant2
obj-$(CONFIG_MIITOOL) += net-tools
obj-$(CONFIG_TOR) += xz zstd zlib libucontext openssl libevent tor
obj-$(CONFIG_RSTP) += rstp
obj-$(CONFIG_OPENLLDP) += openlldp
obj-$(CONFIG_WGETS) += wgets
obj-$(CONFIG_USB) += p910nd usb
ifeq ($(CONFIG_USB),y)
ifneq ($(CONFIG_3G_ONLY),y)
obj-$(CONFIG_USB) += disktype
endif
endif
obj-$(CONFIG_USB_ADVANCED) += hdparm
ifeq ($(CONFIG_X86),y)
obj-$(CONFIG_USB_ADVANCED) += sdparm
endif
obj-$(CONFIG_SDPARM) += sdparm
obj-$(CONFIG_ASTERISK) += libedit zlib ncurses util-linux jansson sqlite asterisk
obj-$(CONFIG_ZAPTEL) += zaptel
obj-$(CONFIG_WAVESAT) += wavesat
obj-$(CONFIG_RT2860APD) += rt2860apd apsta_client
obj-$(CONFIG_POUND) += pound
obj-$(CONFIG_VNCREPEATER) += vncrepeater
obj-$(CONFIG_NPROBE) += nprobe
obj-$(CONFIG_MTR) += mtr
obj-$(CONFIG_SNOOP) += snoop
obj-$(CONFIG_AOSS) += aoss
obj-$(CONFIG_AOSS2) += aoss2 json-c libubox json-c ubus
obj-$(CONFIG_AP_SERV) += ap-serv
obj-$(CONFIG_TOLAPAI) += tolapai
obj-$(CONFIG_BUFFALO) += buffalo_flash
obj-$(CONFIG_BUFFALO_FLASH) += buffalo_flash
#obj-$(CONFIG_RELAYD) += relayd
obj-$(CONFIG_ATH9K) += ath9k 
obj-$(CONFIG_ATH9K) += iw 
obj-$(CONFIG_ATH9K) += crda 
obj-$(CONFIG_ATH9K_DRIVER_ONLY) += libnltiny ath9k iw crda
obj-$(CONFIG_LIBNLTINY) += libnltiny
obj-$(CONFIG_HOTPLUG2) += hotplug2 udev
obj-$(CONFIG_UBOOTENV) += ubootenv envtools
obj-$(CONFIG_DSL_CPE_CONTROL) += dsl_cpe_control atm
obj-$(CONFIG_NLD) += json-c libubox nld
obj-$(CONFIG_NSMD) += json-c nsmd
obj-$(CONFIG_PICOCOM) += picocom
obj-$(CONFIG_OPENDPI) += ndpi-netfilter
obj-$(CONFIG_LLTD) += lltd
obj-$(CONFIG_USBIP) += ncurses util-linux libudev usbip
#obj-$(CONFIG_XTA) += xtables-addons
obj-$(CONFIG_SNORT) += libpcap xz libnfnetlink libnetfilter_queue libdnet daq pcre snort
obj-$(CONFIG_LAGUNA) += gsp_updater
obj-$(CONFIG_VENTANA) += gsp_updater
obj-$(CONFIG_NEWPORT) += gsp_updater
obj-$(CONFIG_POLARSSL) += polarssl
#obj-$(CONFIG_UHTTPD) += cyassl uhttpd pcre lighttpd
ifeq ($(KERNELVERSION),6.1)
obj-$(CONFIG_MSTP) += mstp
endif
ifeq ($(KERNELVERSION),6.1-nss)
obj-$(CONFIG_MSTP) += mstp
endif
ifeq ($(KERNELVERSION),6.6-nss)
obj-$(CONFIG_MSTP) += mstp
endif
ifeq ($(KERNELVERSION),6.6)
obj-$(CONFIG_MSTP) += mstp
endif
ifeq ($(KERNELVERSION),6.12)
obj-$(CONFIG_MSTP) += mstp
endif
ifeq ($(KERNELVERSION),6.12-nss)
obj-$(CONFIG_MSTP) += mstp
endif
#obj-$(CONFIG_PYTHON) += zlib libffi python
obj-$(CONFIG_PYTHON) += python_bin
obj-$(CONFIG_NMAP) += libpcap nmap
obj-$(CONFIG_ARPALERT) += arpalert
obj-$(CONFIG_IPETH) += ipeth
obj-$(CONFIG_IAS) += dns_responder
obj-$(CONFIG_MINIDLNA) += zlib minidlna
obj-$(CONFIG_NRPE) += nrpe
obj-$(CONFIG_LINKS) += links
obj-$(CONFIG_SOFTFLOWD) += softflowd
obj-$(CONFIG_LIGHTTPD) += pcre lighttpd
obj-$(CONFIG_NEXTMEDIAEXTRA) += nextmediaextra
obj-$(CONFIG_LIBQMI) += libffi zlib glib20 libqmi
obj-$(CONFIG_UQMI) += json-c libubox uqmi
obj-$(CONFIG_LIBMBIM) += zlib libffi glib20 libmbim
obj-$(CONFIG_MTDUTILS) += mtd-utils
obj-$(CONFIG_UBIUTILS) += ubi-utils zlib lzo zstd
obj-$(CONFIG_STRONGSWAN) += gmp strongswan sqlite
obj-$(CONFIG_PRIVOXY) += zlib pcre2 privoxy
obj-$(CONFIG_VENTANA) += kobs-ng
obj-$(CONFIG_WEBSERVER) += libffi zlib libzip libucontext openssl glib20 libxml2 libmcrypt lighttpd curl libpng sqlite php8 util-linux
obj-$(CONFIG_TRANSMISSION) += curl transmission zlib
obj-$(CONFIG_CLOUD4WI) += curl zlib
obj-$(CONFIG_UNIWIP) += uniwip_gpio
ifeq ($(CONFIG_OPENSSL),y)
obj-$(CONFIG_MACTELNET) += libucontext openssl openssl-shared openssl-apps mactelnet
endif
obj-$(CONFIG_IPQ6018) += firmwares aq-fw-download
obj-$(CONFIG_MVEBU) += firmwares
obj-$(CONFIG_REALTEK) += firmwares
obj-$(CONFIG_FIRMWARES) += firmwares
obj-$(CONFIG_SERVICEGATE) += servicegate
obj-$(CONFIG_UNBOUND) += unbound
obj-$(CONFIG_JAVA) += java
obj-$(CONFIG_SOFTETHER) += libsodium ncurses readline softether
ifeq ($(KERNELVERSION),4.9)
obj-$(CONFIG_ALPINE) += qca-ssdk qca-ssdk-shell
endif
obj-$(CONFIG_ETHTOOL) += ethtool
#obj-$(CONFIG_ANCHORFREE) += zlib jansson libevent-af hydra
obj-$(CONFIG_F2FS) += util-linux f2fs-tools
obj-$(CONFIG_MTDUTILS) += mtd-utils
obj-$(CONFIG_LSOF) += libtirpc lsof
obj-$(CONFIG_X86) += lsof dcb
obj-$(CONFIG_LIBMNL) += libmnl
obj-$(CONFIG_WIREGUARD) += libmnl wireguard qrencode eop-tunnel
obj-$(CONFIG_EXFAT) += exfat-utils
obj-$(CONFIG_DOSFSTOOLS) += dosfstools
obj-$(CONFIG_FLASHROM) += flashrom
obj-$(CONFIG_SMARTMONTOOLS) += smartmontools
obj-$(CONFIG_SMCROUTE) += smcroute
obj-$(CONFIG_RTL8125) +=  rtl8101 rtl8125 rtl8126 rtl8127 rtl8168
#obj-$(CONFIG_OPROFILE) += oprofile
ifeq ($(CONFIG_BCMMODERN),y)
obj-$(CONFIG_WPS) += brcmwps
endif
#obj-$(CONFIG_80211AC) += emf
#obj-y+=anchorfree
obj-y+=ttraff
#obj-y+=speedtest
obj-$(CONFIG_MKIMAGE) += mkimage
obj-$(CONFIG_SPEEDCHECKER) +=  json-c libubox speedchecker shownf
obj-$(CONFIG_MIKROTIK_BTEST) += mikrotik_btest
obj-$(CONFIG_BKM) += multisim
obj-$(CONFIG_TMK) += multisim

ifneq ($(KERNELVERSION),3.18)
ifneq ($(KERNELVERSION),3.10)
ifneq ($(KERNELVERSION),3.5)
ifneq ($(KERNELVERSION),3.2)
ifneq ($(KERNELVERSION),4.4)
ifneq ($(KERNELVERSION),4.9)
ifneq ($(KERNELVERSION),4.14)
obj-$(CONFIG_ZFS) += util-linux zlib libtirpc libudev curl zfs
CONFIG_ZFS_SUPPORT=y
endif
endif
endif
endif
endif
endif
endif
obj-$(CONFIG_NFS) += util-linux sqlite libxml2 lvm2 keyutils libtirpc rpcbind krb5 libevent nfs-utils
obj-$(CONFIG_SCREEN) += ncurses screen
obj-$(CONFIG_DDRESCUE) += ddrescue
obj-$(CONFIG_I2CTOOLS) += i2ctools
obj-$(CONFIG_RAID) += libudev mdadm raidmanager
obj-$(CONFIG_I2C_GPIO_CUSTOM) += i2c-gpio-custom
obj-$(CONFIG_NEWPORT) += cpt8x
obj-$(CONFIG_RSYNC) += libucontext openssl zstd rsync
ifneq ($(KERNELVERSION),6.1)
ifneq ($(KERNELVERSION),6.1-nss)
ifneq ($(KERNELVERSION),6.6-nss)
ifneq ($(KERNELVERSION),6.6)
ifneq ($(KERNELVERSION),6.12)
ifneq ($(KERNELVERSION),6.12-nss)
obj-$(CONFIG_CAKE) += cake
obj-$(CONFIG_CAKE) += fq_codel_fast
endif
endif
endif
endif
endif
endif
obj-$(CONFIG_SISPMCTL) += comgt sispmctl
ifneq ($(KERNELVERSION),6.1)
ifneq ($(KERNELVERSION),6.1-nss)
ifneq ($(KERNELVERSION),6.6-nss)
ifneq ($(KERNELVERSION),6.6)
ifneq ($(KERNELVERSION),6.12)
ifneq ($(KERNELVERSION),6.12-nss)
obj-$(CONFIG_APFS) += apfs
endif
endif
endif
endif
endif
endif
obj-$(CONFIG_APFS) += apfsprogs
obj-$(CONFIG_SMARTDNS) += smartdns
obj-$(CONFIG_NGINX) += pcre libucontext openssl zlib nginx
ifneq ($(KERNELVERSION),6.1)
ifneq ($(KERNELVERSION),6.1-nss)
ifneq ($(KERNELVERSION),6.6-nss)
ifneq ($(KERNELVERSION),6.6)
ifneq ($(KERNELVERSION),6.12)
ifneq ($(KERNELVERSION),6.12-nss)
obj-$(CONFIG_X86) += yukon
endif
endif
endif
endif
endif
endif
obj-$(CONFIG_X86) += bootconfig lmsensors
obj-$(CONFIG_MRP) += mrp
obj-$(CONFIG_CFM) += cfm
obj-$(CONFIG_HTOP) += ncurses libnl htop
#obj-$(CONFIG_MDNS) += libevent glib20 expat libdaemon avahi
#when dbus is build it will also build avahi-utils like avahi-browse
ifeq ($(CONFIG_MDNS_UTILS),y)
obj-$(CONFIG_MDNS) += expat dbus libdaemon avahi
else
obj-$(CONFIG_MDNS) += expat libdaemon avahi
endif
obj-$(CONFIG_IPSET) += libmnl ipset
obj-$(CONFIG_OCTEON) += lmsensors
obj-$(CONFIG_P7ZIP) += p7zip
obj-$(CONFIG_MEMTESTER) += memtester
obj-$(CONFIG_PLEX) += plex
obj-$(CONFIG_ANTAIRA_AGENT) += curl zlib openssl json-c antaira-agent
obj-$(CONFIG_BOINC) += zlib openssl curl boinc
obj-$(CONFIG_MUSL) += musl
obj-$(CONFIG_JEMALLOC) += jemalloc
obj-$(CONFIG_X86) += cpupower
obj-$(CONFIG_CPUPOWER) += cpupower
obj-$(CONFIG_BTOP) += btop atop glib20

ifeq ($(CONFIG_IPQ806X),y)
obj-$(CONFIG_QCA_NSS) += qca-nss-ipq806x
else
obj-$(CONFIG_QCA_NSS) += qca-nss
endif
obj-$(CONFIG_QCA_NSS) += qca-nss
obj-$(CONFIG_GETCONF) += getconf
obj-$(CONFIG_IPQ6018) += cryptodev
obj-$(CONFIG_IPQ806X) += cryptodev
obj-$(CONFIG_REALTEK) += cryptodev
obj-$(CONFIG_MVEBU) += cryptodev
obj-$(CONFIG_NUT) += nut
obj-$(CONFIG_PROCPS) += ncurses procps
obj-$(CONFIG_BLUEZ) += json-c libffi expat glib20 ncurses readline dbus bluez bluez-tools pcre2
obj-$(CONFIG_IPTOOLS) += libmnl iptools
obj-$(CONFIG_REALTEK) += libubox json-c ubus realtek-poe
obj-$(CONFIG_REALTEKPOE) += libubox json-c ubus realtek-poe
obj-$(CONFIG_BRIDGER) += musl-fts argp-standalone elfutils libbpf libubox ubus libnl-tiny bridger
obj-$(CONFIG_MORSE) += morse_cli hostapd-s1g wpa_supplicant-s1g ncurses libnl wavemon
obj-$(CONFIG_DARKSTAT) += libpcap zlib darkstat

ifneq ($(CONFIG_DIST),"micro")
obj-y+=wrtbwmon 
endif

obj-y+=alarmserver
obj-y+=configs
obj-$(CONFIG_HTTPD) += httpd


obj-configure := $(foreach obj,$(obj-y) $(obj-n),$(obj)-configure)
obj-checkout := $(foreach obj,$(obj-y) $(obj-n),$(obj)-checkout)
obj-update := $(foreach obj,$(obj-y) $(obj-n),$(obj)-update)

ifneq ($(CONFIG_DIST),"micro")
CONFIG_AQOS=y
endif


all:

configs-checkout:
	rm -rf $(TOP)/private
	svn co svn://svn.dd-wrt.com/private $(TOP)/private
	$(TOP)/private/symlinks.sh $(TOP) $(LINUXDIR) $(ARCHITECTURE)
		

configs-update:
#	svn commit -m "faster hand optimized mksquashfs-lzma tool" $(LINUXDIR)
	svn update $(LINUXDIR)
	if [ -d "$(LINUXDIR)/../linux-3.2" ]; then svn update $(LINUXDIR)/../linux-3.2; fi
	if [ -d "$(LINUXDIR)/../linux-3.5" ]; then svn update $(LINUXDIR)/../linux-3.5; fi
	if [ -d "$(LINUXDIR)/../linux-3.10" ]; then svn update $(LINUXDIR)/../linux-3.10; fi
	if [ -d "$(LINUXDIR)/../linux-3.18" ]; then svn update $(LINUXDIR)/../linux-3.18; fi
	if [ -d "$(LINUXDIR)/../linux-4.4" ]; then svn update $(LINUXDIR)/../linux-4.4; fi
	if [ -d "$(LINUXDIR)/../linux-4.9" ]; then svn update $(LINUXDIR)/../linux-4.9; fi
	if [ -d "$(LINUXDIR)/../linux-4.14" ]; then svn update $(LINUXDIR)/../linux-4.14; fi
	if [ -d "$(LINUXDIR)/../linux-6.1" ]; then svn update $(LINUXDIR)/../linux-6.1; fi
	if [ -d "$(LINUXDIR)/../linux-6.1-nss" ]; then svn update $(LINUXDIR)/../linux-6.1-nss; fi
	if [ -d "$(LINUXDIR)/../linux-6.6" ]; then svn update $(LINUXDIR)/../linux-6.6; fi
	if [ -d "$(LINUXDIR)/../linux-6.6-nss" ]; then svn update $(LINUXDIR)/../linux-6.6-nss; fi
	if [ -d "$(LINUXDIR)/../linux-6.12" ]; then svn update $(LINUXDIR)/../linux-6.12; fi
	if [ -d "$(LINUXDIR)/../linux-6.12-nss" ]; then svn update $(LINUXDIR)/../linux-6.12-nss; fi

	svn update $(TOP)/private
	$(TOP)/private/symlinks.sh $(TOP) $(LINUXDIR) $(ARCHITECTURE)

configs-configure:
	@true

configs-clean:
	@true

configs-install:
	@true

configs:
	@true
