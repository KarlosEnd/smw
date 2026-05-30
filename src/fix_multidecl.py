"""
Fix broken multi-variable declarations caused by the previous regex split.
Pattern:  uint16 xpos; xpos = GetSprXPos(k), ypos = GetSprYPos(k);
Should be: uint16 xpos = GetSprXPos(k), ypos = GetSprYPos(k);
OR:
           uint16 xpos; xpos = GetSprXPos(k);
           uint16 ypos; ypos = GetSprYPos(k);

We choose the second form (safest for goto/case scopes).
Also fixes:
 - (TypeName){ ... }  -> TypeName{ ... }   (C4576)
 - remaining C2362 via pattern matching
"""
import re, os, glob

SRC = r"c:\smw\smw pc port\smw\src"

# Pattern: TYPE var; var = EXPR1, var2 = EXPR2;
# The previous regex produced:  `uint16 old_x; old_x = GetSprXPos(k), old_y = GetSprYPos(k);`
# We must split that into two separate statements.
MULTI_RE = re.compile(
    r'^(\s*)(\w[\w\s\*]*?)\s+(\w+);\s*\3\s*=\s*(.*?),\s*(\w+)\s*=\s*(.*?);(\s*)$'
)

# Also fix the compound literal C4576 errors: (TypeName){ ... }
COMPOUND_RE = re.compile(r'\(([A-Z][A-Za-z0-9_]*)\)\s*\{')

# Narrowing: .field = uint16_expr  where field expects uint8
NARROW_RE = re.compile(r'\.(r[0-9]+)\s*=\s*\(uint16\)\(([^)]+)\)')

files_changed = 0
total_multi = 0
total_compound = 0

for pattern in ["smw_*.cpp", "smb1/*.cpp", "smbll/*.cpp", "snes/*.cpp", "platform/**/*.cpp"]:
    for fpath in glob.glob(os.path.join(SRC, "**", "smw_*.cpp"), recursive=True) + \
                 glob.glob(os.path.join(SRC, "..", "**", pattern), recursive=True):
        pass

# Just operate on all .cpp files in src and subdirs
for fpath in glob.glob(os.path.join(SRC, "**", "*.cpp"), recursive=True) + \
             glob.glob(os.path.join(SRC, "..", "smb1", "*.cpp")) + \
             glob.glob(os.path.join(SRC, "..", "smbll", "*.cpp")):
    fpath = os.path.normpath(fpath)
    try:
        with open(fpath, 'r', encoding='utf-8') as f:
            lines = f.readlines()
    except Exception:
        continue

    changed = False
    new_lines = []
    for i, line in enumerate(lines):
        orig = line

        # Fix compound literals: (TypeName){ -> TypeName{
        fixed = COMPOUND_RE.sub(r'\1{', line)
        if fixed != line:
            line = fixed
            total_compound += 1
            changed = True

        # Fix broken multi-decl: `TYPE var; var = EXPR1, var2 = EXPR2;`
        m = MULTI_RE.match(line)
        if m:
            indent   = m.group(1)
            typ      = m.group(2).strip()
            var1     = m.group(3)
            expr1    = m.group(4).strip()
            var2     = m.group(5)
            expr2    = m.group(6).strip()
            # Emit two split declarations
            line = f"{indent}{typ} {var1}; {var1} = {expr1};\n{indent}{typ} {var2}; {var2} = {expr2};\n"
            total_multi += 1
            changed = True

        new_lines.append(line)

    if changed:
        with open(fpath, 'w', encoding='utf-8') as f:
            f.writelines(new_lines)
        files_changed += 1
        print(f"  Fixed: {os.path.basename(fpath)}")

print(f"\nDone. Files changed: {files_changed}, compound literals fixed: {total_compound}, multi-decls fixed: {total_multi}")
