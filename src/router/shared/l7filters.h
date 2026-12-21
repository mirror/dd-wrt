/*
 * l7filters.h - generates main.c for service handling
 *
 * Copyright (C) 2025 Sebastian Gottschall <s.gottschall@dd-wrt.com>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
 *
 * $Id:
 */

#include <l7protocols.h>

static l7filters filters_list[] = {
	{ "100bao", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "1kxun", NDPI_ONLY, 0, NULL },
	{ "accuweather", NDPI_ONLY, 0, NULL },
	{ "activision", NDPI_ONLY, 0, NULL },
#endif
	{ "ad-telemetry", FILTER_CUSTOM, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "adobe_connect", NDPI_ONLY, 0, NULL },
	{ "afp", NDPI_ONLY, 0, NULL },
#endif
	{ "aim", L7_ONLY, 0, NULL },
	{ "aimwebcontent", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "ajp", NDPI_ONLY, 0, NULL },
	{ "akamai", NDPI_ONLY, 0, NULL },
	{ "alibaba", NDPI_ONLY, 0, NULL },
	{ "alicloud", NDPI_ONLY, 0, NULL },
	{ "amazon", NDPI_ONLY, 0, NULL },
	{ "amazonalexa", NDPI_ONLY, 0, NULL },
	{ "amazonaws", NDPI_ONLY, 0, NULL },
	{ "amazonvideo", NDPI_ONLY, 0, NULL },
	{ "amongus", NDPI_ONLY, 0, NULL },
	{ "amqp", NDPI_ONLY, 0, NULL },
	{ "anonymous subscriber", NDPI_RISK, 45, "icloud_private_relay" },
	{ "anthropic", NDPI_ONLY, 0, NULL },
	{ "anydesk", NDPI_ONLY, 0, NULL },
	{ "apache_kafka", NDPI_ONLY, 0, NULL },
	{ "apache_thrift", NDPI_ONLY, 0, NULL },
	{ "apple", NDPI_ONLY, 0, NULL },
	{ "appleicloud", NDPI_ONLY, 0, NULL },
	{ "appleitunes", NDPI_ONLY, 0, NULL },
#endif
#ifdef HAVE_OPENDPI
	{ "applepush", NDPI_ONLY, 0, NULL },
	{ "applesiri", NDPI_ONLY, 0, NULL },
	{ "applestore", NDPI_ONLY, 0, NULL },
	{ "appletvplus", NDPI_ONLY, 0, NULL },
#endif
	{ "ares", PDPI_ONLY, 0, NULL },
	{ "armagetron", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "atg", NDPI_ONLY, 0, NULL },
#endif
	{ "audiogalaxy", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "avast", NDPI_ONLY, 0, NULL },
	{ "avastsecuredns", NDPI_ONLY, 0, NULL },
	{ "aws_cognito", NDPI_ONLY, 0, NULL },
	{ "aws_api_gateway", NDPI_ONLY, 0, NULL },
	{ "aws_kinesis", NDPI_ONLY, 0, NULL },
	{ "aws_ec2", NDPI_ONLY, 0, NULL },
	{ "aws_emr", NDPI_ONLY, 0, NULL },
	{ "aws_s3", NDPI_ONLY, 0, NULL },
	{ "aws_cloudfront", NDPI_ONLY, 0, NULL },
	{ "aws_dynamodb", NDPI_ONLY, 0, NULL },
	{ "azure", NDPI_ONLY, 0, NULL },
	{ "bacnet", NDPI_ONLY, 0, NULL },
	{ "badoo", NDPI_ONLY, 0, NULL },
#endif
	{ "battlefield1942", L7_ONLY, 0, NULL },
	{ "battlefield2", L7_ONLY, 0, NULL },
	{ "battlefield2142", L7_ONLY, 0, NULL },
	{ "bearshare", PDPI_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "beckhoff_ads", NDPI_ONLY, 0, NULL },
	{ "bfcp", NDPI_ONLY, 0, NULL },
	{ "bfd", NDPI_ONLY, 0, NULL },
#endif
	{ "bgp", DPI, 0, NULL },
	{ "biff", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "binary app transfer", NDPI_RISK, 4, "http" },
	{ "bitcoin", NDPI_ONLY, 0, NULL },
#endif
	{ "bittorrent", PDPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "bjnp", NDPI_ONLY, 0, NULL },
	{ "blacknut", NDPI_ONLY, 0, NULL },
	{ "blizzard", NDPI_ONLY, 0, NULL },
	{ "bloomberg", NDPI_ONLY, 0, NULL },
	{ "bluesky", NDPI_ONLY, 0, NULL },
	{ "boosteroid", NDPI_ONLY, 0, NULL },
	{ "c1222", NDPI_ONLY, 0, NULL },
	{ "cachefly", NDPI_ONLY, 0, NULL },
	{ "cactusvpn", NDPI_ONLY, 0, NULL },
	{ "can", NDPI_ONLY, 0, NULL },
	{ "canonical", NDPI_ONLY, 0, NULL },
	{ "capwap", NDPI_ONLY, 0, NULL },
	{ "cassandra", NDPI_ONLY, 0, NULL },
	{ "ceph", NDPI_ONLY, 0, NULL },
	{ "character_ai", NDPI_ONLY, 0, NULL },
	{ "checkmk", NDPI_ONLY, 0, NULL },
#endif
	{ "chikka", L7_ONLY, 0, NULL },
	{ "cimd", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "cip", L7_ONLY, 0, NULL },
	{ "ciscoskinny", NDPI_ONLY, 0, NULL },
#endif
	{ "ciscovpn", DPI, 0, NULL },
	{ "citrix", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "clear-text credentials", NDPI_RISK, 36, "telnet,rsh,imap,smtp,irc,ftp_control,http,pop" },
	{ "clickhouse", NDPI_ONLY, 0, NULL },
	{ "cloudflare", NDPI_ONLY, 0, NULL },
	{ "cloudflarewarp", NDPI_ONLY, 0, NULL },
#endif
	{ "clubbox", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "cnn", NDPI_ONLY, 0, NULL },
	{ "cnp_ip", NDPI_ONLY, 0, NULL },
	{ "coap", NDPI_ONLY, 0, NULL },
	{ "cod_mobile", NDPI_ONLY, 0, NULL },
#endif
	{ "code_red", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "collectd", NDPI_ONLY, 0, NULL },
	{ "corba", NDPI_ONLY, 0, NULL },
#endif
	{ "counterstrike-source", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "cpha", NDPI_ONLY, 0, NULL },
	{ "crashlytics", NDPI_ONLY, 0, NULL },
	{ "crawler/bot", NDPI_RISK, 44, "http" },
	{ "crossfire", NDPI_ONLY, 0, NULL },
	{ "crynet", NDPI_ONLY, 0, NULL },
#endif
	{ "cvs", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "cybersec", NDPI_ONLY, 0, NULL },
	{ "datasaver", NDPI_ONLY, 0, NULL },
	{ "dailymotion", NDPI_ONLY, 0, NULL },
#endif
	{ "dayofdefeat-source", L7_ONLY, 0, NULL },
	{ "dazhihui", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "dazn", NDPI_ONLY, 0, NULL },
	{ "dcerpc", NDPI_ONLY, 0, NULL },
	{ "deezer", NDPI_ONLY, 0, NULL },
	{ "desktop/file sharing", NDPI_RISK, 30, "vnc,rdp,teamviewer" },
#endif
	{ "dhcp", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "dhcpv6", NDPI_ONLY, 0, NULL },
	{ "diameter", NDPI_ONLY, 0, NULL },
	{ "dicom", NDPI_ONLY, 0, NULL },
	{ "digitalocean", NDPI_ONLY, 0, NULL },
	{ "dingtalk", NDPI_ONLY, 0, NULL },
	{ "directv", NDPI_ONLY, 0, NULL },
#endif
#ifdef HAVE_OPENDPI
	{ "discord", NDPI_ONLY, 0, NULL },
	{ "discord_call", NDPI_ONLY, 0, NULL },
	{ "disneyplus", NDPI_ONLY, 0, NULL },
	{ "dlep", NDPI_ONLY, 0, NULL },
	{ "dnp3", NDPI_ONLY, 0, NULL },
#endif
	{ "dns", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "dns message fragmented", NDPI_RISK, 38, "dns" },
	{ "dns packet large", NDPI_RISK, 37, "dns" },
	{ "dns susp dga domain", NDPI_RISK, 16, "dns" },
	{ "dns traffic susp", NDPI_RISK, 23, "dns" },
	{ "dnscrypt", NDPI_ONLY, 0, NULL },
	{ "dofus", NDPI_ONLY, 0, NULL },
	{ "doh_dot", NDPI_ONLY, 0, NULL },
#endif
	{ "doom3", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "dota", L7_ONLY, 0, NULL },
	{ "drda", NDPI_ONLY, 0, NULL },
	{ "dropbox", NDPI_ONLY, 0, NULL },
	{ "dtls", NDPI_ONLY, 0, NULL },
	{ "duckduckgo", NDPI_ONLY, 0, NULL },
	{ "eaq", NDPI_ONLY, 0, NULL },
	{ "easyweather", NDPI_ONLY, 0, NULL },
	{ "ebay", NDPI_ONLY, 0, NULL },
	{ "edgecast", NDPI_ONLY, 0, NULL },
#endif
	{ "edonkey", PDPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "egd", NDPI_ONLY, 0, NULL },
	{ "elasticsearch", NDPI_ONLY, 0, NULL },
	{ "electronicarts", NDPI_ONLY, 0, NULL },
	{ "epicgames", NDPI_ONLY, 0, NULL },
	{ "espn", NDPI_ONLY, 0, NULL },
	{ "ethereum", NDPI_ONLY, 0, NULL },
	{ "ethernetip", NDPI_ONLY, 0, NULL },
	{ "ethersbus", NDPI_ONLY, 0, NULL },
	{ "ethersio", NDPI_ONLY, 0, NULL },
	{ "error code", NDPI_RISK, 43, "dns,snmp,http" },
#endif
	{ "exe", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "facebook", NDPI_ONLY, 0, NULL },
	{ "facebook_messenger", NDPI_ONLY, 0, NULL },
	{ "facebook_reel_story", NDPI_ONLY, 0, NULL },
	{ "facebookvoip", NDPI_ONLY, 0, NULL },
#endif
#ifdef HAVE_OPENDPI
	{ "fastcgi", NDPI_ONLY, 0, NULL },
#endif
	{ "filetopia", L7_ONLY, 0, NULL },
	{ "finger", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "fins", NDPI_ONLY, 0, NULL },
	{ "fix", NDPI_ONLY, 0, NULL },
#endif
	{ "flash", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "flute", NDPI_ONLY, 0, NULL },
	{ "forticlient", NDPI_ONLY, 0, NULL },
	{ "freefire", NDPI_ONLY, 0, NULL },
#endif
	{ "freegate_dns", L7_ONLY, 0, NULL },
	{ "freegate_http", L7_ONLY, 0, NULL },
	{ "freenet", L7_ONLY, 0, NULL },
	{ "ftp", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "ftp_control", NDPI_ONLY, 0, NULL },
	{ "ftps", NDPI_ONLY, 0, NULL },
	{ "ftp_data", NDPI_ONLY, 0, NULL },
	{ "fuze", NDPI_ONLY, 0, NULL },
	{ "gaijin", NDPI_ONLY, 0, NULL },
	{ "gearman", NDPI_ONLY, 0, NULL },
	{ "gearup_booster", NDPI_ONLY, 0, NULL },
	{ "genshinimpact", NDPI_ONLY, 0, NULL },
#endif
#ifdef HAVE_OPENDPI
	//	{ "gambling", NDPI_ONLY, 0, NULL },
	{ "geforcenow", NDPI_ONLY, 0, NULL },
#endif
	{ "gif", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "git", NDPI_ONLY, 0, NULL },
	{ "github", NDPI_ONLY, 0, NULL },
	{ "github_actions", NDPI_ONLY, 0, NULL },
	{ "github_copilot", NDPI_ONLY, 0, NULL },
	{ "github_packages", NDPI_ONLY, 0, NULL },
	{ "gitlab", NDPI_ONLY, 0, NULL },
#endif
	{ "gkrellm", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "glbp", NDPI_ONLY, 0, NULL },
	{ "gmail", NDPI_ONLY, 0, NULL },
#endif
	{ "gnucleuslan", L7_ONLY, 0, NULL },
	{ "gnutella", PDPI, 0, NULL },
	{ "goboogy", L7_ONLY, 0, NULL },
	{ "gogobox", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "google", NDPI_ONLY, 0, NULL },
	{ "googlecall", NDPI_ONLY, 0, NULL },
	{ "googlechat", NDPI_ONLY, 0, NULL },
	{ "googleclassroom", NDPI_ONLY, 0, NULL },
	{ "googlecloud", NDPI_ONLY, 0, NULL },
	{ "googledocs", NDPI_ONLY, 0, NULL },
	{ "googledrive", NDPI_ONLY, 0, NULL },
	{ "googlemeet", NDPI_ONLY, 0, NULL },
	{ "googlemaps", NDPI_ONLY, 0, NULL },
	{ "googleservices", NDPI_ONLY, 0, NULL },
#endif
	{ "gopher", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "goto", NDPI_ONLY, 0, NULL },
#endif
	{ "gtalk", L7_ONLY, 0, NULL },
	{ "gtalk1", L7_ONLY, 0, NULL },
	{ "gtalk2", L7_ONLY, 0, NULL },
	{ "gtalk_file", L7_ONLY, 0, NULL },
	{ "gtalk_file_1", L7_ONLY, 0, NULL },
	{ "gtalk_vista", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "gtp", NDPI_ONLY, 0, NULL },
	{ "gtp_c", NDPI_ONLY, 0, NULL },
	{ "gtp_prime", NDPI_ONLY, 0, NULL },
	{ "gtp_u", NDPI_ONLY, 0, NULL },
#endif
	{ "guildwars2", DPI, 0, NULL },
	{ "h323", DPI, 0, NULL },
	{ "halflife2-deathmatch", L7_ONLY, 0, NULL },
	{ "hamachi1", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "hamachi", NDPI_ONLY, 0, NULL },
	{ "haproxy", NDPI_ONLY, 0, NULL },
	{ "hart_ip", NDPI_ONLY, 0, NULL },
	{ "hbo", NDPI_ONLY, 0, NULL },
	{ "hclnotes", NDPI_ONLY, 0, NULL },
#endif
	{ "hddtemp", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "hl7", NDPI_ONLY, 0, NULL },
	{ "hls", NDPI_ONLY, 0, NULL },
#endif
	{ "hotline", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "heroes_of_the_storm", NDPI_ONLY, 0, NULL },
	{ "hislip", NDPI_ONLY, 0, NULL },
	{ "hotspotshield", NDPI_ONLY, 0, NULL },
	{ "hp_virtgrp", NDPI_ONLY, 0, NULL },
	{ "hsrp", NDPI_ONLY, 0, NULL },
#else
	{ "hotspot-shield", L7_ONLY, 0, NULL },
#endif
	{ "html", L7_ONLY, 0, NULL },
	{ "http", DPI, 0, NULL },
	{ "http-dap", L7_ONLY, 0, NULL },
	{ "http-freshdownload", L7_ONLY, 0, NULL },
	{ "http-itunes", L7_ONLY, 0, NULL },
	{ "http-rtsp", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "http_connect", NDPI_ONLY, 0, NULL },
	{ "http_proxy", NDPI_ONLY, 0, NULL },
	{ "http2", NDPI_ONLY, 0, NULL },
#endif
	{ "httpaudio", L7_ONLY, 0, NULL },
	{ "httpcachehit", L7_ONLY, 0, NULL },
	{ "httpcachemiss", L7_ONLY, 0, NULL },
	{ "httpvideo", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "http obsolete server", NDPI_RISK, 47, "http" },
	{ "http susp content", NDPI_RISK, 25, "http" },
	{ "http susp header", NDPI_RISK, 14, "http" },
	{ "http susp user-agent", NDPI_RISK, 11, "http" },
	{ "http susp url", NDPI_RISK, 13, "http" },
	{ "http/tls/quic numeric hostname/sni", NDPI_RISK, 12, "http,tls,quic" },
	{ "huawei", NDPI_ONLY, 0, NULL },
	{ "huawei_cloud", NDPI_ONLY, 0, NULL },
	{ "hulu", NDPI_ONLY, 0, NULL },
	{ "i3d", NDPI_ONLY, 0, NULL },
	{ "iax", NDPI_ONLY, 0, NULL },
	{ "icecast", NDPI_ONLY, 0, NULL },
	{ "icloudprivaterelay", NDPI_ONLY, 0, NULL },
	{ "icmpv6", NDPI_ONLY, 0, NULL },
#endif
	{ "icq_file", L7_ONLY, 0, NULL },
	{ "icq_file_1", L7_ONLY, 0, NULL },
	{ "icq_file_2", L7_ONLY, 0, NULL },
	{ "icq_login", L7_ONLY, 0, NULL },
	{ "ident", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "idn domain name", NDPI_RISK, 42, "dns,http,quic,fastcgi,tls,smtp" },
	{ "iec60870", NDPI_ONLY, 0, NULL },
	{ "Iec62056", NDPI_ONLY, 0, NULL },
	{ "ieee_c37118", NDPI_ONLY, 0, NULL },
	{ "iflix", NDPI_ONLY, 0, NULL },
	{ "iheartradio", NDPI_ONLY, 0, NULL },
#endif
	{ "imap", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "imaps", NDPI_ONLY, 0, NULL },
#endif
	{ "imesh", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "imo", NDPI_ONLY, 0, NULL },
	{ "instagram", NDPI_ONLY, 0, NULL },
	{ "ip_ah", NDPI_ONLY, 0, NULL },
	{ "ip_egp", NDPI_ONLY, 0, NULL },
	{ "ip_esp", NDPI_ONLY, 0, NULL },
	{ "ip_gre", NDPI_ONLY, 0, NULL },
	{ "ip_igmp", NDPI_ONLY, 0, NULL },
	{ "ip_icmp", NDPI_ONLY, 0, NULL },
	{ "ip_in_ip", NDPI_ONLY, 0, NULL },
	{ "ip_ospf", NDPI_ONLY, 0, NULL },
	{ "ip_pim", NDPI_ONLY, 0, NULL },
	{ "ip_sctp", NDPI_ONLY, 0, NULL },
#endif
	{ "ipp", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "ipsec", NDPI_ONLY, 0, NULL },
	{ "iqiyi", NDPI_ONLY, 0, NULL },
#endif
	{ "irc", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "iris", NDPI_ONLY, 0, NULL },
	{ "iso9506_1_mms", NDPI_ONLY, 0, NULL },
#endif
	{ "jabber", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "janitorai", NDPI_ONLY, 0, NULL },
#endif
	{ "jpeg", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "jrmi", NDPI_ONLY, 0, NULL },
	{ "json", NDPI_ONLY, 0, NULL },
	{ "json_rpc", NDPI_ONLY, 0, NULL },
	{ "kakaotalk", NDPI_ONLY, 0, NULL },
	{ "kakaotalk_voice", NDPI_ONLY, 0, NULL },
#endif
	{ "kazaa", PDPI_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "kcp", PDPI_ONLY, 0, NULL },
	{ "kerberos", NDPI_ONLY, 0, NULL },
	{ "kick", NDPI_ONLY, 0, NULL },
	{ "kik", NDPI_ONLY, 0, NULL },
	{ "kismet", NDPI_ONLY, 0, NULL },
	{ "known proto on non std port", NDPI_RISK, 5, "all" },
	{ "knxnet_ip", NDPI_ONLY, 0, NULL },
#endif
	{ "kugoo", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "l2tp", NDPI_ONLY, 0, NULL },
	{ "lagofast", NDPI_ONLY, 0, NULL },
	{ "lastfm", NDPI_ONLY, 0, NULL },
	{ "ldap", NDPI_ONLY, 0, NULL },
	{ "ldp", NDPI_ONLY, 0, NULL },
	{ "libp2p", NDPI_ONLY, 0, NULL },
	{ "likee", NDPI_ONLY, 0, NULL },
	{ "line", NDPI_ONLY, 0, NULL },
	{ "line_call", NDPI_ONLY, 0, NULL },
	{ "linkedin", NDPI_ONLY, 0, NULL },
	{ "lisp", NDPI_ONLY, 0, NULL },
#endif
	{ "live365", L7_ONLY, 0, NULL },
	{ "liveforspeed", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "livestream", NDPI_ONLY, 0, NULL },
	{ "llmnr", NDPI_ONLY, 0, NULL },
	{ "lol_wild_rift", NDPI_ONLY, 0, NULL },
#endif
	{ "lpd", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "lustre", NDPI_ONLY, 0, NULL },
	{ "malformed packet", NDPI_RISK, 17, "icmp,icmpv6,munin,tivoconnect,collectd,ipsec,tls,natpmp,fastcgi,dns,tftp,http" },
	{ "malicious ja3 fingerp.", NDPI_RISK, 28, "tls" },
	{ "malicious ssl cert/sha1 fingerp.", NDPI_RISK, 29, "tls" },
	{ "mastodon", NDPI_ONLY, 0, NULL },
	{ "matter", NDPI_ONLY, 0, NULL },
	{ "mdns", NDPI_ONLY, 0, NULL },
	{ "megaco", NDPI_ONLY, 0, NULL },
	{ "melsec", NDPI_ONLY, 0, NULL },
	{ "memcached", NDPI_ONLY, 0, NULL },
	{ "meraki_cloud", NDPI_ONLY, 0, NULL },
	{ "meshtastic", NDPI_ONLY, 0, NULL },
	{ "mgcp", NDPI_ONLY, 0, NULL },
	{ "microsoft", NDPI_ONLY, 0, NULL },
	{ "microsoft365", NDPI_ONLY, 0, NULL },
	{ "mikrotik", NDPI_ONLY, 0, NULL },
	{ "mining", NDPI_ONLY, 0, NULL },
	{ "minor issues", NDPI_RISK, 49, "dns" },
	{ "missing sni tls extn", NDPI_RISK, 24, "tls" },
	{ "modbus", NDPI_ONLY, 0, NULL },
#endif
	{ "mohaa", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "monero", NDPI_ONLY, 0, NULL },
	{ "mongodb", NDPI_ONLY, 0, NULL },
	{ "mozilla", NDPI_ONLY, 0, NULL },
	{ "ms_teams_call", NDPI_ONLY, 0, NULL },
	{ "mudfish", NDPI_ONLY, 0, NULL },
	{ "mullvad", NDPI_ONLY, 0, NULL },
	{ "mumble", NDPI_ONLY, 0, NULL },
	{ "munin", NDPI_ONLY, 0, NULL },
#endif
	{ "mp3", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "mpeg_ts", NDPI_ONLY, 0, NULL },
	{ "mpegdash", NDPI_ONLY, 0, NULL },
	{ "mqtt", NDPI_ONLY, 0, NULL },
	{ "ms_onedrive", NDPI_ONLY, 0, NULL },
	{ "ms_rpch", NDPI_ONLY, 0, NULL },
	{ "msdo", NDPI_ONLY, 0, NULL },
	{ "msgpack", NDPI_ONLY, 0, NULL },
#endif
	{ "msn-filetransfer", L7_ONLY, 0, NULL },
	{ "msnmessenger", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "mssql-tds", NDPI_ONLY, 0, NULL },
#endif
	{ "mute", PDPI_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "mysql", NDPI_ONLY, 0, NULL },
#endif
#ifdef HAVE_OPENDPI
	{ "nano", NDPI_ONLY, 0, NULL },
#endif
	{ "napster", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "natpmp", NDPI_ONLY, 0, NULL },
	{ "nats", NDPI_ONLY, 0, NULL },
	{ "naver", NDPI_ONLY, 0, NULL },
#endif
	{ "nbns", L7_ONLY, 0, NULL },
	{ "ncp", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "nebula", NDPI_ONLY, 0, NULL },
	{ "nestlogsink", NDPI_ONLY, 0, NULL },
	{ "netease_games", DPI, 0, NULL },
#endif
	{ "netbios", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "netflix", NDPI_ONLY, 0, NULL },
	{ "netflow", NDPI_ONLY, 0, NULL },
	{ "netmotion", NDPI_ONLY, 0, NULL },
	{ "nexon", NDPI_ONLY, 0, NULL },
	{ "nfs", NDPI_ONLY, 0, NULL },
#endif
	{ "nimda", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "nintendo", NDPI_ONLY, 0, NULL },
#endif
	{ "nntp", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "noe", NDPI_ONLY, 0, NULL },
	{ "nomachine", NDPI_ONLY, 0, NULL },
	{ "nordvpn", NDPI_ONLY, 0, NULL },
	{ "ntop", NDPI_ONLY, 0, NULL },
#endif
	{ "ntp", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "nvidia", NDPI_ONLY, 0, NULL },
	{ "ocs", NDPI_ONLY, 0, NULL },
	{ "ocsp", NDPI_ONLY, 0, NULL },
#endif
	{ "ogg", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "oicq", NDPI_ONLY, 0, NULL },
	{ "ookla", NDPI_ONLY, 0, NULL },
	{ "opc_ua", NDPI_ONLY, 0, NULL },
	{ "opendns", NDPI_ONLY, 0, NULL },
	{ "openflow", NDPI_ONLY, 0, NULL },
	{ "openvpn", NDPI_ONLY, 0, NULL },
	{ "openwire", NDPI_ONLY, 0, NULL },
	{ "opera_vpn", NDPI_ONLY, 0, NULL },
	{ "oracle", NDPI_ONLY, 0, NULL },
	{ "ospf", NDPI_ONLY, 0, NULL },
	{ "outlook", NDPI_ONLY, 0, NULL },
	{ "paltalk", NDPI_ONLY, 0, NULL },
	{ "pandora", NDPI_ONLY, 0, NULL },
	{ "paramountplus", NDPI_ONLY, 0, NULL },
	{ "pastebin", NDPI_ONLY, 0, NULL },
	{ "path_of_exile", NDPI_ONLY, 0, NULL },
#endif
	{ "pcanywhere", L7_ONLY, 0, NULL },
	{ "pdf", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "peacock", L7_ONLY, 0, NULL },
//      { "periodic flow", NDPI_RISK, 48, NULL }, /* unused */
#endif
	{ "perl", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "pfcp", NDPI_ONLY, 0, NULL },
	{ "pgm", NDPI_ONLY, 0, NULL },
	{ "pia", NDPI_ONLY, 0, NULL },
	{ "pinterest", NDPI_ONLY, 0, NULL },
	{ "playstation", NDPI_ONLY, 0, NULL },
	{ "playstore", NDPI_ONLY, 0, NULL },
	{ "pluralsight", NDPI_ONLY, 0, NULL },
#endif
	{ "png", L7_ONLY, 0, NULL },
	{ "poco", L7_ONLY, 0, NULL },
	{ "pop3", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "pops", NDPI_ONLY, 0, NULL },
	{ "possible exploit", NDPI_RISK, 40, "tls,fastcgi,http,quic" },
	{ "postgresql", NDPI_ONLY, 0, NULL },
#endif
	{ "postscript", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "powershell", NDPI_ONLY, 0, NULL },
#endif
	{ "pplive", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "pptp", NDPI_ONLY, 0, NULL },
	{ "ptpv2", NDPI_ONLY, 0, NULL },
#endif
	{ "pre_icq_login", L7_ONLY, 0, NULL },
	{ "pre_msn_login", L7_ONLY, 0, NULL },
	{ "pre_urlblock", L7_ONLY, 0, NULL },
	{ "pre_yahoo_login", L7_ONLY, 0, NULL },
	{ "pressplay", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "profinet_io", NDPI_ONLY, 0, NULL },
	{ "protobuf", NDPI_ONLY, 0, NULL },
	{ "proton", NDPI_ONLY, 0, NULL },
	{ "proton_mail", NDPI_ONLY, 0, NULL },
	{ "proton_pass", NDPI_ONLY, 0, NULL },
	{ "proton_drive", NDPI_ONLY, 0, NULL },
	{ "proton_calendar", NDPI_ONLY, 0, NULL },
	{ "proton_docs", NDPI_ONLY, 0, NULL },
	{ "proton_wallet", NDPI_ONLY, 0, NULL },
	{ "proton_lumo", NDPI_ONLY, 0, NULL },
	{ "proton_meet", NDPI_ONLY, 0, NULL },
	{ "protonvpn", NDPI_ONLY, 0, NULL },
	{ "psiphon", NDPI_ONLY, 0, NULL },
#endif
	{ "qianlong", L7_ONLY, 0, NULL },
	{ "qq", DPI, 0, NULL },
	{ "qq_login", L7_ONLY, 0, NULL },
	{ "qq_login_1", L7_ONLY, 0, NULL },
	{ "qq_tcp_file", L7_ONLY, 0, NULL },
	{ "qq_udp_file", L7_ONLY, 0, NULL },
	{ "qqdownload_1", L7_ONLY, 0, NULL },
	{ "qqdownload_2", L7_ONLY, 0, NULL },
	{ "qqdownload_3", L7_ONLY, 0, NULL },
	{ "qqfile", L7_ONLY, 0, NULL },
	{ "qqgame", L7_ONLY, 0, NULL },
	{ "qqlive", L7_ONLY, 0, NULL },
	{ "qqlive2", L7_ONLY, 0, NULL },
	{ "quake-halflife", L7_ONLY, 0, NULL },
	{ "quake1", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "quic", NDPI_ONLY, 0, NULL },
#endif
	{ "quicktime", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "radius", NDPI_ONLY, 0, NULL },
#endif
	{ "radmin", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "raft", NDPI_ONLY, 0, NULL },
	{ "raknet", NDPI_ONLY, 0, NULL },
#endif
	{ "rar", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "rce injection", NDPI_RISK, 3, "http,http_connect,http_proxy" },
#endif
	{ "rdp", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "reddit", NDPI_ONLY, 0, NULL },
#endif
	{ "replaytv-ivs", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "resp", NDPI_ONLY, 0, NULL },
	{ "riotgames", NDPI_ONLY, 0, NULL },
	{ "ripe_atlas", NDPI_ONLY, 0, NULL },
	//      { "risky asn", NDPI_RISK, 26, NULL },
	{ "risky domain name", NDPI_RISK, 27, "dns" },
#endif
	{ "rlogin", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "rmcp", NDPI_ONLY, 0, NULL },
	{ "rockstar_games", NDPI_ONLY, 0, NULL },
	{ "roblox", NDPI_ONLY, 0, NULL },
	{ "roughtime", NDPI_ONLY, 0, NULL },
#endif
	{ "rpm", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "rsh", NDPI_ONLY, 0, NULL },
	{ "rsync", NDPI_ONLY, 0, NULL },
	{ "rtcp", NDPI_ONLY, 0, NULL },
#endif
	{ "rtf", L7_ONLY, 0, NULL },
	{ "rtmp", DPI, 0, NULL },
	{ "rtp", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "rtps", NDPI_ONLY, 0, NULL },
#endif
	{ "rtsp", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "rumble", NDPI_ONLY, 0, NULL },
#endif
	{ "runesofmagic", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "rutube", L7_ONLY, 0, NULL },
	{ "rx", NDPI_ONLY, 0, NULL },
	{ "samsung_sdp", NDPI_ONLY, 0, NULL },
	{ "s7comm", NDPI_ONLY, 0, NULL },
	{ "s7comm_plus", NDPI_ONLY, 0, NULL },
	{ "salesforce", NDPI_ONLY, 0, NULL },
	{ "sap", NDPI_ONLY, 0, NULL },
	{ "sbe", NDPI_ONLY, 0, NULL },
	{ "sd-rtn", NDPI_ONLY, 0, NULL },
	{ "service-location", NDPI_ONLY, 0, NULL },
	{ "sflow", NDPI_ONLY, 0, NULL },
#endif
#ifdef HAVE_OPENDPI
	{ "shein", NDPI_ONLY, 0, NULL },
	{ "showtime", NDPI_ONLY, 0, NULL },
	{ "signal", NDPI_ONLY, 0, NULL },
	{ "signalvoip", NDPI_ONLY, 0, NULL },
	{ "sina", NDPI_ONLY, 0, NULL },
	{ "sina_weibo", NDPI_ONLY, 0, NULL },
#endif
	{ "sip", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "siriusxmradio", NDPI_ONLY, 0, NULL },
#endif
	{ "skypeout", L7_ONLY, 0, NULL },
	{ "skypetoskype", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "slack", NDPI_ONLY, 0, NULL },
#endif
	{ "smb", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "smb insecure vers", NDPI_RISK, 20, "smb" },
	{ "smbv1", NDPI_ONLY, 0, NULL },
	{ "smbv23", NDPI_ONLY, 0, NULL },
	{ "smpp", NDPI_ONLY, 0, NULL },
#endif
	{ "smtp", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "smtps", NDPI_ONLY, 0, NULL },
	{ "snapchat", NDPI_ONLY, 0, NULL },
	{ "snapchatcall", NDPI_ONLY, 0, NULL },
#endif
	{ "snmp", DPI, 0, NULL },
	{ "snmp-mon", L7_ONLY, 0, NULL },
	{ "snmp-trap", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "soap", NDPI_ONLY, 0, NULL },
#endif
	{ "socks", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "softether", NDPI_ONLY, 0, NULL },
	{ "someip", NDPI_ONLY, 0, NULL },
	{ "sonos", NDPI_ONLY, 0, NULL },
#endif
	{ "soribada", L7_ONLY, 0, NULL },
	{ "soulseek", PDPI_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "soundcloud", NDPI_ONLY, 0, NULL },
	{ "source_engine", NDPI_ONLY, 0, NULL },
	{ "spotify", NDPI_ONLY, 0, NULL },
	{ "sql injection", NDPI_RISK, 2, "http,http_connect,http_proxy" },
	{ "srtp", NDPI_ONLY, 0 },
#endif
	{ "ssdp", DPI, 0, NULL },
	{ "ssh", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "ssh obsolete cli ver/cipher", NDPI_RISK, 18, "ssh" },
	{ "ssh obsolete ser ver/cipher", NDPI_RISK, 19, "ssh" },
#endif
	{ "ssl", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "steam", NDPI_ONLY, 0, NULL },
#endif
	{ "stomp", DPI, 0, NULL },
	{ "stun", DPI, 0, NULL },
	{ "subspace", L7_ONLY, 0, NULL },
	{ "subversion", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "supercell", NDPI_ONLY, 0, NULL },
	{ "surfshark", NDPI_ONLY, 0, NULL },
	{ "susp entropy", NDPI_RISK, 35, "icmp" },
	{ "syncthing", NDPI_ONLY, 0, NULL },
	{ "syslog", NDPI_ONLY, 0, NULL },
	{ "tailscale", NDPI_ONLY, 0, NULL },
	{ "taobao", NDPI_ONLY, 0, NULL },
#endif
	{ "tar", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "targusdataspeed", NDPI_ONLY, 0, NULL },
	{ "tcp connection issues", NDPI_RISK, 50, "all" },
#endif
	{ "teamfortress2", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "teams", NDPI_ONLY, 0, NULL },
#endif
	{ "teamspeak", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "temu", NDPI_ONLY, 0, NULL },
#endif
	{ "teamviewer", DPI, 0, NULL },
	{ "teamviewer1", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "tencentvideo", NDPI_ONLY, 0, NULL },
	{ "telegram", NDPI_ONLY, 0, NULL },
	{ "telegram_voip", NDPI_ONLY, 0, NULL },
#endif
	{ "telnet", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "tencent", NDPI_ONLY, 0, NULL },
	{ "tencentgames", NDPI_ONLY, 0, NULL },
	{ "teredo", NDPI_ONLY, 0, NULL },
#endif
	{ "tesla", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "tesla_services", NDPI_ONLY, 0, NULL },
	{ "teso", NDPI_ONLY, 0, NULL },
	{ "text with non-printable chars", NDPI_RISK, 39, "tls,fastcgi,quic,http,dns" },
#endif
	{ "tftp", DPI, 0, NULL },
	{ "thecircle", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "threads", NDPI_ONLY, 0, NULL },
	{ "threema", NDPI_ONLY, 0, NULL },
#endif
	{ "thunder5_see", L7_ONLY, 0, NULL },
	{ "thunder5_tcp", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "tidal", NDPI_ONLY, 0, NULL },
	{ "tiktok", NDPI_ONLY, 0, NULL },
	{ "tinc", NDPI_ONLY, 0, NULL },
	{ "tivoconnect", NDPI_ONLY, 0, NULL },
	{ "tls", NDPI_ONLY, 0, NULL },
	{ "tls cert about to expire", NDPI_RISK, 41, "tls" },
	{ "tls cert expired", NDPI_RISK, 9, "tls" },
	{ "tls cert mismatch", NDPI_RISK, 10, "tls" },
	{ "tls cert validity too long", NDPI_RISK, 32, "tls" },
	{ "tls fatal alert", NDPI_RISK, 34, "tls" },
	{ "tls not carrying https", NDPI_RISK, 15, "tls" },
	{ "tls obsolete (v1.1 or older)", NDPI_RISK, 7, "tls" },
	{ "tls self signed cert", NDPI_RISK, 6, "tls" },
	{ "tls susp esni usage", NDPI_RISK, 20, "tls" },
	{ "tls susp extn", NDPI_RISK, 33, "tls" },
	{ "tls weak cipher", NDPI_RISK, 8, "tls" },

	{ "tocaboca", NDPI_ONLY, 0, NULL },
#endif
	{ "tonghuashun", L7_ONLY, 0, NULL },
	{ "tor", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "tplink_shp", NDPI_ONLY, 0, NULL },
	{ "trdp", NDPI_ONLY, 0, NULL },
	{ "tristation", NDPI_ONLY, 0, NULL },
	{ "truphone", NDPI_ONLY, 0, NULL },
#endif
	{ "tsp", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "tumblr", NDPI_ONLY, 0, NULL },
	{ "tunein", NDPI_ONLY, 0, NULL },
	{ "tunnelbear", NDPI_ONLY, 0, NULL },
	{ "tuya_lp", NDPI_ONLY, 0, NULL },
	{ "twitch", NDPI_ONLY, 0, NULL },
	{ "twitter", NDPI_ONLY, 0, NULL },
	{ "ubiquiti", NDPI_ONLY, 0, NULL },
#endif
	{ "ubnt-telemetry", FILTER_CUSTOM, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "ubntac2", NDPI_ONLY, 0, NULL },
	{ "uftp", NDPI_ONLY, 0, NULL },
	{ "ultrasurf", NDPI_ONLY, 0, NULL },
	{ "umas", NDPI_ONLY, 0, NULL },
	{ "uncommon tls alpn", NDPI_RISK, 31, "tls" },
	{ "unidirectional traffic", NDPI_RISK, 46, "all" },
	{ "unsafe protocol", NDPI_RISK, 22, "all" },
#endif
	{ "unset", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "usenet", NDPI_ONLY, 0, NULL },
#endif
	{ "uucp", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "valve_sdr", NDPI_ONLY, 0, NULL },
#endif
	{ "validcertssl", L7_ONLY, 0, NULL },
	{ "ventrilo", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "viber", NDPI_ONLY, 0, NULL },
	{ "viber_voip", NDPI_ONLY, 0, NULL },
	{ "vimeo", NDPI_ONLY, 0, NULL },
	{ "vivox", NDPI_ONLY, 0, NULL },
	{ "vk", NDPI_ONLY, 0, NULL },
	{ "vmware", NDPI_ONLY, 0, NULL },
#endif
	{ "vnc", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "vrrp", NDPI_ONLY, 0, NULL },
	{ "vudu", NDPI_ONLY, 0, NULL },
	{ "vxlan", NDPI_ONLY, 0, NULL },
	{ "warcraft3", NDPI_ONLY, 0, NULL },
#endif
	{ "waste", PDPI_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "waze", NDPI_ONLY, 0, NULL },
	{ "webdav", NDPI_ONLY, 0, NULL },
	{ "webex", NDPI_ONLY, 0, NULL },
#endif
	{ "webmail_163", L7_ONLY, 0, NULL },
	{ "webmail_gmail", L7_ONLY, 0, NULL },
	{ "webmail_hinet", L7_ONLY, 0, NULL },
	{ "webmail_hotmail", L7_ONLY, 0, NULL },
	{ "webmail_pchome", L7_ONLY, 0, NULL },
	{ "webmail_qq", L7_ONLY, 0, NULL },
	{ "webmail_seednet", L7_ONLY, 0, NULL },
	{ "webmail_sina", L7_ONLY, 0, NULL },
	{ "webmail_sohu", L7_ONLY, 0, NULL },
	{ "webmail_tom", L7_ONLY, 0, NULL },
	{ "webmail_url", L7_ONLY, 0, NULL },
	{ "webmail_yahoo", L7_ONLY, 0, NULL },
	{ "webmail_yam", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "websocket", NDPI_ONLY, 0, NULL },
	{ "wechat", NDPI_ONLY, 0, NULL },
	{ "whatsapp", NDPI_ONLY, 0, NULL },
	{ "whatsappcall", NDPI_ONLY, 0, NULL },
	{ "whatsappfiles", NDPI_ONLY, 0, NULL },
#endif
	{ "whois", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "whois-das", NDPI_ONLY, 0, NULL },
	{ "wikipedia", NDPI_ONLY, 0, NULL },
#endif
	{ "windows-telemetry", FILTER_CUSTOM, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "windowsupdate", NDPI_ONLY, 0, NULL },
	{ "windscribe", NDPI_ONLY, 0, NULL },
#endif
	{ "winmx", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "wireguard", NDPI_ONLY, 0, NULL },
	{ "worldofkungfu", NDPI_ONLY, 0, NULL },
#endif
	{ "worldofwarcraft", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "wsd", NDPI_ONLY, 0, NULL },
#endif
	{ "x11", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "xbox", NDPI_ONLY, 0, NULL },
#endif
	{ "xboxlive", L7_ONLY, 0, NULL },
	{ "xdcc", PDPI_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "xdmcp", NDPI_ONLY, 0, NULL },
	{ "xiaomi", NDPI_ONLY, 0, NULL },
	{ "xss attack", NDPI_RISK, 1, "http,http_connect,http_proxy" },
#endif
	{ "xunlei", L7_ONLY, 0, NULL },
	{ "yahoo", DPI, 0, NULL },
	{ "yahoo_camera", L7_ONLY, 0, NULL },
	{ "yahoo_file", L7_ONLY, 0, NULL },
	{ "yahoo_login", L7_ONLY, 0, NULL },
	{ "yahoo_voice", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "yandex", NDPI_ONLY, 0, NULL },
	{ "yandex_alice", NDPI_ONLY, 0, NULL },
	{ "yandex_cloud", NDPI_ONLY, 0, NULL },
	{ "yandex_direct", NDPI_ONLY, 0, NULL },
	{ "yandex_disk", NDPI_ONLY, 0, NULL },
	{ "yandex_mail", NDPI_ONLY, 0, NULL },
	{ "yandex_market", NDPI_ONLY, 0, NULL },
	{ "yandex_metrika", NDPI_ONLY, 0, NULL },
	{ "yandex_music", NDPI_ONLY, 0, NULL },
	{ "yggdrasil", NDPI_ONLY, 0, NULL },
	{ "yojimbo", DPI, 0, NULL },
#endif
	{ "youtube", DPI, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "youtube_kids", NDPI_ONLY, 0, NULL },
	{ "youtubeupload", NDPI_ONLY, 0, NULL },
	{ "z3950", NDPI_ONLY, 0, NULL },
	{ "zabbix", NDPI_ONLY, 0, NULL },
	{ "zeromq", NDPI_ONLY, 0, NULL },
#endif
	{ "zip", L7_ONLY, 0, NULL },
	{ "zmaap", L7_ONLY, 0, NULL },
#ifdef HAVE_OPENDPI
	{ "zoom", NDPI_ONLY, 0, NULL },
	{ "zug", NDPI_ONLY, 0, NULL },
#endif
	{ 0, 0, 0, NULL },
};
