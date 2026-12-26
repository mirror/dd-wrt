/*
 * alarmserver.c
 *
 * Copyright (C) 2005 - 2025 Sebastian Gottschall <s.gottschall@dd-wrt.com>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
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

/*
receiver for hikvision (and other brands with compatible feature) alarm server function which allows to trigger events by running commands. 
i use it for running a command on a external linux server which analyses current video captures for human presence.
most of the event types are reverse engineered. some might be still missing
*/
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/sysinfo.h>
#include <time.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <utils.h>
#include <broadcom.h>
#include <dd_defs.h>
#include <ctype.h>
#include <revision.h>

static int wfsendfile(int fd, off_t offset, size_t nbytes, webs_t wp);
static char *wfgets(char *buf, int len, webs_t fp, int *eof);
size_t wfwrite(void *buf, size_t size, size_t n, webs_t fp);
static size_t wfread(void *buf, size_t size, size_t n, webs_t fp);
static int wfclose(webs_t fp);
int wfflush(webs_t fp);

static char *getXMLTag(const char *p, const char *tag, char *buf, size_t buflen)
{
	char begin[64];
	char end[64];
	sprintf(begin, "<%s>", tag);
	sprintf(end, "</%s>", tag);
	char *s = strstr(p, begin);
	char *e = strstr(p, end);
	if (!s || !e)
		return NULL;
	s += strlen(begin);
	size_t len = e - s + 1;
	int cnt = 0;
	int i;
	for (i = 0; i < len; i++) {
		unsigned char c = s[i];
		if ((isalnum(c) || c == '.' || c == '-' || c == ':' || c == '_' || c == '+' || c == ' ') && cnt < buflen - 2)
			buf[cnt++] = c;
	}
	buf[cnt++] = 0;
	return buf;
}

struct hikvision_dispatch {
	const char *filename;
	int (*handler)(const char *filename, const char *buf, size_t len);
};

static int hik_generic(const char *filename, const char *mem, size_t len)
{
	char s_date[128];
	char s_name[128];
	char s_desc[128];
	char s_addr[128];
	char *date = getXMLTag(mem, "dateTime", s_date, sizeof(s_date));
	char *name = getXMLTag(mem, "channelName", s_name, sizeof(s_name));
	char *desc = getXMLTag(mem, "eventDescription", s_desc, sizeof(s_desc));
	char *addr = getXMLTag(mem, "ipAddress", s_addr, sizeof(s_addr));

	/*	static int lastevent = -(5 * 60);
	int new = time(NULL);
	if (new < lastevent)
		lastevent = new;
	if ((new - lastevent) < (5 * 60)) {
		dd_loginfo("alarmserver", "ignore event from %s (time delta %d)", addr ? addr : "N/A", new - lastevent);
		return 0;
	}
	lastevent = new;*/

	if (filename && date && name && desc && addr) {
		dd_loginfo("alarmserver", "Alarmserver: received %s event from %s", desc, addr);
		sysprintf("%s \\\"%s\\\" \\\"%s\\\" \\\"%s\\\" \\\"%s\\\" \\\"%s\\\"", nvram_safe_get("alarmserver_cmd"), filename,
			  date, addr, name, desc);
		return 0;
	} else if (date && name && desc && addr) {
		dd_loginfo("alarmserver", "Alarmserver: received %s event from %s", desc, addr);
		sysprintf("%s \\\"unspecified\\\" \\\"%s\\\" \\\"%s\\\" \\\"%s\\\" \\\"%s\\\"", nvram_safe_get("alarmserver_cmd"),
			  date, addr, name, desc);
		return 0;
	}
	dd_loginfo("alarmserver", "Alarmserver: event parse error from addr %s name=%s, desc=%s, date=%s", addr ? addr : "N/A",
		   name ? name : "N/A", desc ? desc : "N/A", date ? date : "N/A");
	return -1;
}

static struct hikvision_dispatch dispatch[] = {
	/* v2, still need a nanddump of newer cams for getting all events */
	{ "MoveDetection.xml", hik_generic },
	{ "scenechange.xml", hik_generic },
	{ "AudioException.xml", hik_generic },
	{ "hderror.xml", hik_generic }, // should we ignore this?
	{ "fielddetection", hik_generic },
	/* v1 */
	{ "Motion alarm", hik_generic },
	{ "disc error alarm", hik_generic },
	{ "shelteralarm alarm", hik_generic },
	{ "facedetection alarm", hik_generic },
	{ "defocus alarm", hik_generic },
	{ "scenechangedetection alarm", hik_generic },
	{ "shelteralarm", hik_generic },
	{ "fielddetection alarm", hik_generic },
	{ "linedetection alarm", hik_generic },
	{ "regionEntrance alarm", hik_generic },
	{ "regionExit alarm", hik_generic },
	{ "loitering alarm", hik_generic },
	{ "group alarm", hik_generic },
	{ "rapidMove alarm", hik_generic },
	{ "parking alarm", hik_generic },
	{ "unattendedBaggage alarm", hik_generic },
	{ "videoloss alarm", hik_generic },
	{ "vehicledetection alarm", hik_generic },
	{ "audioexception alarm", hik_generic },
	{ "nicBroken alarm", hik_generic },
	{ "ipConflict alarm", hik_generic },
	{ "illAccess alarm", hik_generic },
	{ "illaccess alarm", hik_generic },
};

static int alarmserver_in(char *url, webs_t wp, size_t len, char *boundary)
{
	char buf[1024];
	wp->restore_ret = EINVAL;
	int i;
	if (nvram_match("alarmserver", "1")) {
		/*
	 * Look for our part 
	 */
		dd_logdebug("httpd", "enter %s\n", __func__);
		int v2 = 0;
		while (len > 0) {
			if (!wfgets(buf, MIN(len + 1, sizeof(buf)), wp, NULL))
				return -1;
			dd_logdebug("httpd", "%s\n", buf);
			len -= strlen(buf);
			/* there are 2 different protocol versions out there */
			if (!strncasecmp(buf, "Content-Disposition:", 20)) {
				v2 = 1;
				break;
			}
			if (!strncasecmp(buf, "<?xml version=\"1.0\"", 18)) {
				break;
			}
		}
/* extract filename */ #
		char *filename = strstr(buf, "name=\"");
		if (filename) {
			filename += 6;
			char *p = strchr(filename, '"');
			if (p)
				*p = 0;
		}

		/*
	 * Skip boundary and headers 
	 */
		if (v2) {
			while (len > 0) {
				if (!wfgets(buf, sizeof(buf), wp, NULL))
					return -1;
				len -= strlen(buf);
				if (!strcmp(buf, "\n") || !strcmp(buf, "\r\n"))
					break;
			}
		}

		unsigned short count;
		char *mem = malloc(len);
		if (!mem) {
			return -1;
		}
		wfread(mem, len, 1, wp);
		mem[len] = 0;
		char s_desc[128];
		char *desc = getXMLTag(mem, "eventDescription", s_desc, sizeof(s_desc));
		if (filename) {
			for (i = 0; i < sizeof(dispatch) / sizeof(dispatch[0]); i++)
				if (!strcmp(dispatch[i].filename, filename)) {
					dispatch[i].handler(filename, mem, len);
					goto out;
				}
			dd_loginfo("alarmserver", "Alarmserver: received unknown file event %s", filename);
			hik_generic(desc, mem, len);

		} else {
			for (i = 0; i < sizeof(dispatch) / sizeof(dispatch[0]); i++)
				if (!strcmp(dispatch[i].filename, desc)) {
					dispatch[i].handler(desc, mem, len);
					goto out;
				}
			dd_loginfo("alarmserver", "Alarmserver: received unknown event %s", desc);
			hik_generic(desc, mem, len);
		}
out:;

		debug_free(mem);
	}
	return 0;
}

size_t websWrite(webs_t wp, char *fmt, ...);

static int alarmserver_out(unsigned char method, struct mime_handler *handler, char *path, webs_t wp)
{
	websWrite(wp, "HikVision/Abus compatible Alarmserver\n");
	websDone(wp, 200);
	dd_logdebug("httpd", "alarm: path %s\n", path);
	char *addr = wp->http_client_ip;
	char check[INET6_ADDRSTRLEN + 1];
	getipv4fromipv6(check, addr);
	addr = check;
	dd_loginfo("alarmserver", "Alarmserver: received event from %s", addr);
	struct tm tm;
	time_t t;
	time(&t);
	localtime_r(&t, &tm);
	char date[200];
	strftime(date, 200, "%FT%T%z", &tm);
	sysprintf("%s \\\"unspecified\\\" \\\"%s\\\" \\\"%s\\\" \\\"%s\\\" \\\"%s\\\"", nvram_safe_get("alarmserver_cmd"), date,
		  addr, "generic", "alarm");
	return 0;
}
int do_ej(unsigned char method, struct mime_handler *handler, char *path, webs_t stream);
