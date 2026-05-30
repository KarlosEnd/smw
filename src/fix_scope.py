import os
import re
import subprocess
import sys

def main():
    print("Running MSBuild to collect C2360 and C2362 errors...")
    cmd = [
        r"C:\Program Files\Microsoft Visual Studio\2022\Community\MSBuild\Current\Bin\MSBuild.exe",
        r"c:\smw\smw pc port\smw\smw.sln",
        "/p:Configuration=Debug",
        "/p:Platform=x64"
    ]
    
    result = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding='utf-8', errors='replace')
    
    # Regex to match:
    # c:\smw\smw pc port\smw\src\smw_02.cpp(6263,3): error C2360: la inicialización de 'v2' se omite en la etiqueta 'case'
    # c:\smw\smw pc port\smw\src\smw_03.cpp(3818,16): error C2362: "goto LABEL_31" omitió la inicialización de ''t'
    # Or English versions
    
    pattern = re.compile(r"^(.*?)\((\d+),\d+\):\s*error\s+(C2360|C2362)[^']*'([^']+)'")
    
    fixes = {}
    lines_to_modify = []
    
    for line in result.stdout.splitlines():
        match = pattern.search(line)
        if match:
            file_path = match.group(1).strip()
            line_num = int(match.group(2))
            error_code = match.group(3)
            # The variable name might have a trailing quote due to regex, let's clean it
            var_name = match.group(4).strip("'")
            
            if file_path not in fixes:
                fixes[file_path] = set()
            fixes[file_path].add((line_num, var_name))

    if not fixes:
        print("No C2360 or C2362 errors found!")
        return

    print(f"\nFound errors in {len(fixes)} files. Analyzing lines...\n")
    
    modifications = []
    
    for file_path, errors in fixes.items():
        if not os.path.exists(file_path):
            continue
            
        with open(file_path, "r", encoding='utf-8') as f:
            lines = f.readlines()
            
        # We need to find the declaration of var_name above or at line_num.
        # But wait, C2360/C2362 point to the `case` or `goto` line, NOT the declaration line!
        # Ah! "la inicialización de 'v2' se omite en la etiqueta 'case'".
        # The error points to the `case` or the `goto` that jumps over the initialization.
        # This means the variable `v2` is declared SOMEWHERE in the same block.
        # We need to find `type v2 = ...;` in the file.
        
        # To be safe, we will just regex search for `\b(\w+)\s+{var_name}\s*=\s*(.*);` in the file.
        for line_num_err, var_name in errors:
            # We will just look through the whole file for the variable declaration, 
            # specifically `uint8 v2 = ...` or `int v2 = ...` or `uint16 v2 = ...`.
            # Since these are decompiled, types are usually standard.
            decl_pattern = re.compile(rf"^(\s*)(const\s+)?([A-Za-z_][A-Za-z0-9_]*\s*\*?)\s+{re.escape(var_name)}\s*=\s*(.*);")
            
            for i, line in enumerate(lines):
                m = decl_pattern.match(line)
                if m:
                    indent = m.group(1)
                    const_str = m.group(2) if m.group(2) else ""
                    type_str = m.group(3).strip()
                    expr = m.group(4)
                    
                    original = line.strip()
                    # Cannot split const declarations without removing const, so we just remove const for local vars
                    proposed = f"{type_str} {var_name}; {var_name} = {expr};"
                    
                    if original != proposed and f"{type_str} {var_name};" not in original:
                        modifications.append({
                            'file': os.path.basename(file_path),
                            'line': i + 1,
                            'original': original,
                            'proposed': proposed
                        })
                        # we replace in our buffer so we don't propose twice for same var if there are multiple gotos
                        lines[i] = f"{indent}{proposed}\n"
            
        # Write back to file
        with open(file_path, "w", encoding='utf-8') as f:
            f.writelines(lines)

    
    if not modifications:
        print("Could not find simple declarations to split.")
        return
        
    print(f"I am proposing {len(modifications)} modifications. Here are the first 10 examples:")
    for m in modifications[:10]:
        print(f"[{m['file']}:{m['line']}]")
        print(f"  - {m['original']}")
        print(f"  + {m['proposed']}\n")
        
    print(f"(and {len(modifications) - 10} more similar modifications...)")

if __name__ == "__main__":
    main()
