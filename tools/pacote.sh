#!/bin/bash
# monta dist/ForgeAndChill-windows.zip com o .exe de entrega e o LEIA-ME
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
python3 - <<'PY'
import zipfile
z = zipfile.ZipFile('dist/ForgeAndChill-windows.zip', 'w', zipfile.ZIP_DEFLATED, compresslevel=9)
z.write('build/ForgeAndChill.exe', 'Forge and Chill/ForgeAndChill.exe'); z.write('dist/LEIA-ME.txt', 'Forge and Chill/LEIA-ME.txt'); z.close()
print('ok', zipfile.ZipFile('dist/ForgeAndChill-windows.zip').testzip())
PY
