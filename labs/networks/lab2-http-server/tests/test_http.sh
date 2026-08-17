#!/usr/bin/env bash
# test_http.sh: acceptance tests for milestones 2-3.
# Requires curl.
set -u

cd "$(dirname "$0")/.."

PORT=8080
BASE="http://localhost:$PORT"
PASS=0
FAIL=0

check() {
    if [ "$2" -eq 0 ]; then
        echo "PASS: $1"; PASS=$((PASS+1))
    else
        echo "FAIL: $1"; FAIL=$((FAIL+1))
    fi
}

make -s server || { echo "FAIL: build"; exit 1; }

./server tests/www >/dev/null 2>&1 &
SRV_PID=$!
trap 'kill $SRV_PID 2>/dev/null' EXIT
sleep 0.3

kill -0 "$SRV_PID" 2>/dev/null
check "server starts" $?

# 200 on /
code=$(curl -s -o /dev/null -w '%{http_code}' "$BASE/")
[ "$code" = "200" ]
check "GET / returns 200 (got $code)" $?

# / serves index.html content
curl -s "$BASE/" | grep -q "It works."
check "GET / serves index.html body" $?

# content-type html
curl -sI "$BASE/" | grep -qi '^content-type: text/html'
check "Content-Type text/html for /" $?

# content-type css
curl -sI "$BASE/style.css" | grep -qi '^content-type: text/css'
check "Content-Type text/css for style.css" $?

# content-length correct for a known file
expected=$(wc -c < tests/www/image-placeholder.txt)
got=$(curl -sI "$BASE/image-placeholder.txt" | tr -d '\r' \
      | awk 'tolower($1)=="content-length:" {print $2}')
[ "$got" = "$expected" ]
check "Content-Length exact for txt file (want $expected, got ${got:-none})" $?

# body length matches header
blen=$(curl -s "$BASE/image-placeholder.txt" | wc -c)
[ "$blen" = "$expected" ]
check "body byte count matches Content-Length" $?

# 404
code=$(curl -s -o /dev/null -w '%{http_code}' "$BASE/does-not-exist.html")
[ "$code" = "404" ]
check "missing file returns 404 (got $code)" $?

# 405 on POST
code=$(curl -s -o /dev/null -w '%{http_code}' -X POST -d x=1 "$BASE/")
[ "$code" = "405" ]
check "POST returns 405 (got $code)" $?

# path traversal blocked
code=$(curl -s -o /dev/null -w '%{http_code}' --path-as-is "$BASE/../../../etc/passwd")
[ "$code" = "400" ] || [ "$code" = "404" ]
check "path traversal blocked with 400/404 (got $code)" $?

# malformed request line -> 400 (raw bytes via bash /dev/tcp)
code=$(exec 3<>/dev/tcp/localhost/$PORT \
       && printf 'NOT A VALID REQUEST\r\n\r\n' >&3 \
       && head -1 <&3 | awk '{print $2}'; exec 3<&- 3>&-)
[ "$code" = "400" ]
check "garbage request line returns 400 (got ${code:-none})" $?

# keep-alive: two requests, one connection (curl reports reuse on stderr with -v)
curl -sv "$BASE/" "$BASE/style.css" 2>&1 >/dev/null | grep -qi 're-using existing connection'
check "keep-alive: curl re-uses the connection" $?

kill -0 "$SRV_PID" 2>/dev/null
check "server still alive at end" $?

echo
echo "passed $PASS, failed $FAIL"
[ "$FAIL" -eq 0 ]
