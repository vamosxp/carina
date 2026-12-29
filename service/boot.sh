#!/bin/sh
# Run at start-up by Homebrew Channel, through a link in /var/lib/webosbrew/init.d, and by the
# installer. Keeps the service going until the app is removed.
AT=/media/developer/apps/usr/palm/applications/com.carina.home/service
DATA=/var/lib/carina
[ -f "$AT/main.js" ] || exit 0
mkdir -p "$DATA"
if [ "$1" != loop ]; then
  [ -f "$DATA/pid" ] && kill -0 "$(cat "$DATA/pid")" 2>/dev/null && grep -q carina "/proc/$(cat "$DATA/pid")/cmdline" 2>/dev/null && exit 0
  setsid sh "$AT/boot.sh" loop </dev/null >/dev/null 2>&1 &
  exit 0
fi
echo $$ > "$DATA/pid"
while [ -f "$AT/main.js" ]; do
  [ "$(wc -c < "$DATA/log" 2>/dev/null || echo 0)" -gt 200000 ] && mv "$DATA/log" "$DATA/log.old"
  node "$AT/main.js" >> "$DATA/log" 2>&1
  sleep 3
done
