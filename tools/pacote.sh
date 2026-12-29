#!/bin/bash
# monta dist/BrasaEBreu-windows.zip com o .exe de entrega e o LEIA-ME
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"; cd "$ROOT"
python3 - <<'PY'
import zipfile
z = zipfile.ZipFile('dist/BrasaEBreu-windows.zip', 'w', zipfile.ZIP_DEFLATED, compresslevel=9)
z.write('build/BrasaEBreu.exe', 'Brasa e Breu/BrasaEBreu.exe'); z.write('dist/LEIA-ME.txt', 'Brasa e Breu/LEIA-ME.txt'); z.close()
print('ok', zipfile.ZipFile('dist/BrasaEBreu-windows.zip').testzip())
PY
