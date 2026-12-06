"""Check local Markdown links, SVG syntax, metadata versions and the quick start."""

import argparse
import json
from pathlib import Path
import re
import sys
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[1]
DOCUMENTS = [ROOT / name for name in (
    "README.md", "CHANGELOG.md", "extras/test/README.md", "tools/simulator/README.md"
)]


def anchors(text):
    text = re.sub(r"```.*?```", "", text, flags=re.S)
    result = set()
    counts = {}
    for heading in re.findall(r"^#{1,6}\s+(.+)$", text, flags=re.M):
        slug = re.sub(r"[^\w\- ]", "", heading.lower()).replace(" ", "-")
        count = counts.get(slug, 0)
        counts[slug] = count + 1
        result.add(f"{slug}-{count}" if count else slug)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--export-sketch", type=Path)
    args = parser.parse_args()
    errors = []
    for document in DOCUMENTS:
        content = document.read_text(encoding="utf-8")
        for target in re.findall(r"!?\[[^\]]*\]\(([^\s)]+)\)", content):
            if re.match(r"^[a-zA-Z]+:", target):
                continue
            path, _, fragment = target.partition("#")
            resolved = (document.parent / path).resolve() if path else document
            if not resolved.exists():
                errors.append(f"{document.relative_to(ROOT)}: missing {target}")
            elif fragment and resolved.suffix == ".md":
                if fragment not in anchors(resolved.read_text(encoding="utf-8")):
                    errors.append(f"{document.relative_to(ROOT)}: unknown anchor {target}")
    for svg in (ROOT / "docs/images").glob("*.svg"):
        ET.parse(svg)
    properties = dict(line.split("=", 1) for line in
                      (ROOT / "library.properties").read_text(encoding="utf-8").splitlines()
                      if "=" in line)
    manifest = json.loads((ROOT / "library.json").read_text(encoding="utf-8"))
    if properties["version"] != manifest["version"]:
        errors.append("Metadata versions do not match")
    readme = (ROOT / "README.md").read_text(encoding="utf-8")
    sketches = re.findall(r"```cpp\n(.*?)```", readme, flags=re.S)
    if len(sketches) != 1:
        errors.append("Expected exactly one complete README quick-start sketch")
    if errors:
        print("\n".join(errors), file=sys.stderr)
        return 1
    if args.export_sketch:
        args.export_sketch.mkdir(parents=True, exist_ok=True)
        destination = args.export_sketch / (args.export_sketch.name + ".ino")
        destination.write_text(sketches[0], encoding="utf-8")
        print(f"Exported {destination}")
    print("Documentation links, anchors, SVGs and metadata are valid.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
