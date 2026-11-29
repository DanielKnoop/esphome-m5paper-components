#!/usr/bin/env python3
# SPDX-License-Identifier: MIT
"""Check component file integrity and, optionally, pinned upstream source bytes."""
import argparse
import hashlib
import json
from pathlib import Path
import urllib.request

ROOT = Path(__file__).resolve().parents[1]


def sha256(data):
    return hashlib.sha256(data).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--upstream", action="store_true")
    args = parser.parse_args()
    manifest = json.loads((ROOT / "sources.json").read_text())
    expected = set()
    upstream = {}
    for item in manifest["files"]:
        path = ROOT / item["path"]
        if not path.is_file() or sha256(path.read_bytes()) != item["sha256"]:
            raise SystemExit(f"Local checksum mismatch: {item['path']}")
        expected.add(item["path"])
        for source in item.get("upstream", []) + item.get("design_references", []):
            key = (source["repository"], source["ref"], source["path"])
            if key in upstream and upstream[key] != source["sha256"]:
                raise SystemExit(f"Conflicting source checksums: {key}")
            upstream[key] = source["sha256"]
    actual = {
        p.relative_to(ROOT).as_posix()
        for p in (ROOT / "components").rglob("*")
        if p.is_file() and p.suffix in {".py", ".cpp", ".h"}
    }
    if actual != {p for p in expected if p.startswith("components/")}:
        raise SystemExit("Component inventory is incomplete or contains removed files")
    if args.upstream:
        for (repository, ref, path), digest in upstream.items():
            if ref in {"main", "master", "dev"}:
                raise SystemExit(f"Unpinned source: {repository}/{ref}")
            url = f"https://raw.githubusercontent.com/{repository}/{ref}/{path}"
            with urllib.request.urlopen(url, timeout=30) as response:
                if sha256(response.read()) != digest:
                    raise SystemExit(f"Upstream checksum mismatch: {repository}/{ref}/{path}")
    print(f"Verified {len(manifest['files'])} local files" +
          (f" and {len(upstream)} pinned source references" if args.upstream else ""))


if __name__ == "__main__":
    main()
