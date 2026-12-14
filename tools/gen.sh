#!/data/data/com.termux/files/usr/bin/bash
# Regenerate src/gen/ for one program: TENCHU_PROG=main|menu|ending (default main), or "all".
set -e
cd "$(dirname "$0")/.."
P=${TENCHU_PROG:-main}
[ "$P" = all ] && P="main menu ending"
for p in $P; do
  case $p in
    main) proj="$HOME/tenchu/project" ;;
    *)    proj="$HOME/tenchu/project-$p" ;;
  esac
  [ "$p" = main ] || [ -d "src/game/$p" ] || { echo "$p: no src/game/$p, skipped"; continue; }
  python3 -I tools/gen_port.py "$proj" . "$p"
done
