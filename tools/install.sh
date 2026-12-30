#!/bin/sh
# Runs on the TV as root: sh install.sh <folder with the two .ipk files>
D=${1:-/media/developer/temp}; A=/media/developer/apps/usr/palm/applications
# Closing Home has the TV go to its last input: it is opened again at the end, if it was in front.
luna-send -n 1 luna://com.webos.applicationManager/getForegroundAppInfo '{}' | grep -q '"com.carina.home"' && HOME_UP=1
for id in com.carina.home com.carina.home.overlay; do
  luna-send -n 1 luna://com.webos.applicationManager/closeByAppId "{\"id\":\"$id\"}" >/dev/null
  # The TV tells each step, and how many differs: listened to until it says how it ended.
  R=/tmp/carina-install.$$; : > "$R"; n=0
  luna-send -w 60000 -n 60 luna://com.webos.appInstallService/dev/install "{\"id\":\"$id\",\"ipkUrl\":\"$D/$id.ipk\",\"subscribe\":true}" > "$R" 2>/dev/null & P=$!
  while [ $n -lt 60 ] && ! grep -qiE '"(installed|install failed)"|"returnValue":false|"errorCode":-' "$R"; do sleep 1; n=$((n + 1)); done
  kill $P 2>/dev/null; wait $P 2>/dev/null
  if grep -q '"installed"' "$R"; then echo "$id installed"; else echo "$id was NOT installed:"; tail -n 1 "$R"; fi
  rm -f "$R"
done
[ -f "$A/com.carina.home/service/boot.sh" ] || { echo "Carina is not there"; exit 1; }
mkdir -p /var/lib/webosbrew/init.d
# Homebrew Channel runs what it finds here at start-up, if it may be run.
chmod 755 "$A/com.carina.home/service/boot.sh"
ln -sf "$A/com.carina.home/service/boot.sh" /var/lib/webosbrew/init.d/50-carina
if [ -f /var/lib/carina/pid ]; then P=$(cat /var/lib/carina/pid); for f in /proc/[0-9]*/stat; do set -- $(cut -d" " -f1,4 "$f" 2>/dev/null); [ "$2" = "$P" ] && tr "\0" " " < "/proc/$1/cmdline" | grep -q "carina.*main.js" && kill "$1"; done; fi
sh "$A/com.carina.home/service/boot.sh"
[ -z "$HOME_UP" ] || luna-send -n 1 luna://com.webos.applicationManager/launch '{"id":"com.carina.home"}' >/dev/null
