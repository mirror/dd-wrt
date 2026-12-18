darkstat-configure:
	cd darkstat && rm -f config.cache
	cd darkstat && libtoolize
	cd darkstat && aclocal
	cd darkstat && autoconf
	cd darkstat && autoheader
	cd darkstat && autoreconf -vfi
	cd darkstat && ./configure --prefix=/usr --host=$(ARCH)-linux \
	--disable-debug \
	--with-pcap=$(TOP)/libpcap \
	--with-chroot-dir=/var/empty \
	ac_cv_search_setproctitle=no \
	ac_cv_search_strlcpy=no \
	ac_cv_search_strlcat=no \
	CFLAGS="-I$(TOP)/zlib -I$(TOP)/libpcap -DNEED_PRINTF $(LTO) $(MIPS16_OPT)" \
	LDFLAGS="-L$(TOP)/zlib -L$(TOP)/libpcap  $(LDLTO)"

darkstat:
	gcc $(TOP)/darkstat/static/hex-ify.c -o $(TOP)/darkstat/hex-ify
	gcc $(TOP)/darkstat/static/c-ify.c -o $(TOP)/darkstat/c-ify
	cd $(TOP)/darkstat && ./c-ify style_css <static/style.css >stylecss.h && ./c-ify graph_js <static/graph.js >graphjs.h && ./hex-ify favicon_png <static/favicon.png >favicon.h
	$(MAKE) -C darkstat
	install -D $(TOP)/darkstat/config/darkstat.webservices $(TOP)/httpd/ej_temp/darkstat.webservices

darkstat-clean:
	if test -e "darkstat/Makefile"; then make -C darkstat clean; fi
	@true

darkstat-install:
	$(MAKE) -C darkstat install DESTDIR=$(INSTALLDIR)/darkstat
	rm -rf $(INSTALLDIR)/darkstat/usr/share
	install -D $(TOP)/darkstat/config/darkstat.nvramconfig $(INSTALLDIR)/darkstat/etc/config/darkstat.nvramconfig
	install -D $(TOP)/darkstat/config/darkstat.webservices $(INSTALLDIR)/darkstat/etc/config/darkstat.webservices
