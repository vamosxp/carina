#!/bin/sh
# Runs on the TV as root: sh install.sh <folder with the two .ipk files>
D=${1:-/media/developer/temp}; A=/media/developer/apps/usr/palm/applications
for id in com.carina.home com.carina.home.overlay; do
  luna-send -n 1 luna://com.webos.applicationManager/closeByAppId "{\"id\":\"$id\"}" >/dev/null
  luna-send -w 25000 -n 8 luna://com.webos.appInstallService/dev/install "{\"id\":\"$id\",\"ipkUrl\":\"$D/$id.ipk\",\"subscribe\":true}" | grep -q '"installed"' && echo "$id installed" || echo "$id: not confirmed"
done
[ -f "$A/com.carina.home/service/boot.sh" ] || { echo "Carina is not there"; exit 1; }
mkdir -p /var/lib/webosbrew/init.d
# Homebrew Channel runs what it finds here at start-up, if it may be run.
chmod 755 "$A/com.carina.home/service/boot.sh"
ln -sf "$A/com.carina.home/service/boot.sh" /var/lib/webosbrew/init.d/50-carina
if [ -f /var/lib/carina/pid ]; then P=$(cat /var/lib/carina/pid); for f in /proc/[0-9]*/stat; do set -- $(cut -d" " -f1,4 "$f" 2>/dev/null); [ "$2" = "$P" ] && tr "\0" " " < "/proc/$1/cmdline" | grep -q "carina.*main.js" && kill "$1"; done; fi
sh "$A/com.carina.home/service/boot.sh"
