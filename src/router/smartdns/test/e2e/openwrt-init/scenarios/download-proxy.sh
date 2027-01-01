# The proxy of one downloaded file is not used for the files after it.
setup 53
cat > /usr/bin/wget-test <<'WGET'
#!/bin/sh
for url; do :; done
echo "$url ${http_proxy:-none} ${https_proxy:-none}" >> /tmp/wget.calls
while [ $# -gt 0 ]; do [ "$1" != -O ] || echo > "$2"; shift; done
WGET
chmod 755 /usr/bin/wget-test
rm -f /usr/bin/wget
ln -s wget-test /usr/bin/wget
sd_set proxy_server http://192.0.2.9:3128
for name in first second; do
	uci -q batch > /dev/null <<UCI
add smartdns download-file
set smartdns.@download-file[-1].name='$name'
set smartdns.@download-file[-1].type='other'
set smartdns.@download-file[-1].url='http://example/$name'
UCI
done
uci set smartdns.@download-file[0].use_proxy=1
uci commit smartdns
$INIT updatefiles > /dev/null 2>&1
same "with the proxy" "http://example/first http://192.0.2.9:3128 http://192.0.2.9:3128" "$(sed -n 1p /tmp/wget.calls)"
same "without it" "http://example/second none none" "$(sed -n 2p /tmp/wget.calls)"
