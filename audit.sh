#!/usr/bin/env bash
# Run the exact graph and generating-function checks from the repository root.
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p audit-data
for n in 2 3 4 5 6 7 8 9; do
  path="audit-data/graph$n.g6"
  if [[ ! -f "$path" ]]; then
    curl -fLsS --max-time 90 --retry 2 "https://users.cecs.anu.edu.au/~bdm/data/graph$n.g6" -o "$path.part"
    mv "$path.part" "$path"
  fi
done
python3 - <<'PY'
from pathlib import Path
from hashlib import sha256
for row in Path("graphs.sha256").read_text().splitlines():
    expected, name = row.split()
    path = Path("audit-data") / name
    if sha256(path.read_bytes()).hexdigest() != expected:
        raise SystemExit(f"Hash mismatch. Remove {path} and rerun.")
print("Graph data hashes verified.")
PY
"${CXX:-c++}" -O2 -std=c++17 check.cpp -o audit-data/check
audit-data/check audit-data > audit-data/observed.txt
diff -u counts.txt audit-data/observed.txt
python3 coefficients.py > audit-data/predicted.txt
diff -u coefficients.txt audit-data/predicted.txt
cat audit-data/observed.txt
echo "Graph enumeration and generating-function checks passed."
