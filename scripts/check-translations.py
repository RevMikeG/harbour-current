#!/usr/bin/env python3
"""Validate ID catalogues against source without requiring the SDK."""
from pathlib import Path
import re
import json
import xml.etree.ElementTree as ET

root = Path(__file__).resolve().parents[1]
sources = list((root / "qml").rglob("*.qml")) + list((root / "src").glob("*.cpp"))
used = {}
for path in sources:
    text = path.read_text(encoding="utf-8")
    for m in re.finditer(r'(?:qsTrId|qtTrId)\("([^"]+)"', text):
        prefix = text[:m.start()]
        annotation = re.search(r'//% ("(?:[^"\\]|\\.)*")\s*$', prefix)
        if not annotation:
            annotation = re.search(
                r'/\*% ("(?:[^"\\]|\\.)*")\s*\*/\s*$',
                prefix
            )
        assert annotation, f"{path}: missing annotation for {m[1]}"
        source = json.loads(annotation[1])
        assert m[1] not in used or used[m[1]] == source, m[1]
        used[m[1]] = source
for lang in ("en", "de"):
    messages = ET.parse(root / f"translations/harbour-current-{lang}.ts").findall(".//message")
    ids = {m.attrib["id"] for m in messages}
    assert len(ids) == len(messages), f"{lang}: duplicate IDs"
    assert ids == set(used), f"{lang}: missing {set(used)-ids}; unused {ids-set(used)}"
    for m in messages:
        source = m.findtext("source")
        assert source == used[m.attrib["id"]], m.attrib["id"]
        t = m.find("translation")
        assert t is not None and t.get("type") != "unfinished"
        forms = t.findall("numerusform") if m.get("numerus") == "yes" else [t]
        assert len(forms) == (2 if m.get("numerus") == "yes" else 1)
        for form in forms:
            assert form.text and form.text.strip(), m.attrib["id"]
            assert sorted(re.findall(r"%[1-9n]", source)) == sorted(re.findall(r"%[1-9n]", form.text)), m.attrib["id"]
    print(f"PASS: {lang}, {len(ids)} annotated translation IDs")
