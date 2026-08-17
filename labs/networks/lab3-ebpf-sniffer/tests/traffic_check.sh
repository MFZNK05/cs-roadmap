#!/usr/bin/env bash
# traffic_check.sh: semi-automated check for part A.
# Runs the sniffer for 30 packets while generating known traffic, then
# prints a manual checklist. Needs sudo.
set -u

cd "$(dirname "$0")/.."

make -s sniffer_raw || { echo "FAIL: build"; exit 1; }

echo "== starting sniffer for 30 packets (sudo)..."
sudo ./sniffer_raw -c 30 > /tmp/sniff.out 2>/tmp/sniff.summary &
SNIF_PID=$!
sleep 0.5

echo "== generating traffic: curl example.com + one DNS query"
curl -s -o /dev/null http://example.com || true
getent hosts anthropic.com >/dev/null || true

wait "$SNIF_PID"

echo
echo "== sniffer output (first 15 lines):"
head -15 /tmp/sniff.out
echo
echo "== summary:"
cat /tmp/sniff.summary
echo
cat <<'EOF'
== MANUAL CHECKLIST (verify by eye):
 [ ] TCP lines show port 80 or 443 on one side (the curl)
 [ ] A UDP line shows port 53 (the DNS lookup), unless cached
 [ ] Flags on the first TCP lines follow handshake order: [S], [S/A], [A]
 [ ] Run `sudo tcpdump -i any -n -c 10 tcp` and compare 5-tuples: same shape
 [ ] summary counters: total == tcp + udp + other
EOF
