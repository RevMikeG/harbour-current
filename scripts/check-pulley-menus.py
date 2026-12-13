#!/usr/bin/env python3
from pathlib import Path
import re
root=Path(__file__).resolve().parents[1]
# Remove strings/comments before counting nested QML object braces.
pattern = r"""("(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|//[^\n]*|/\*[\s\S]*?\*/)"""
failed=False
menus=0
for path in sorted((root/"qml").rglob("*.qml")):
    source=re.sub(pattern," ",path.read_text())
    for match in re.finditer(r"\b(?:PullDownMenu|PushUpMenu)\s*\{",source):
        menus+=1
        depth=1
        end=match.end()
        while end<len(source) and depth:
            depth+=(source[end]=="{")-(source[end]=="}")
            end+=1
        if depth: raise SystemExit(f"Unclosed pulley menu: {path}")
        count=len(re.findall(r"\bMenuItem\s*\{",source[match.end():end]))
        print(f"{'PASS' if count<=4 else 'FAIL'} {path.name}: {count} pulley items")
        failed |= count>4
if not menus: raise SystemExit("No pulley menus found; check scanner")
raise SystemExit(int(failed))
