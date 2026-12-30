#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Generador automático de documentación de la API Lua para SMW PC Port.

Escanea los archivos C++ del proyecto buscando:
  - Funciones binding Lua_* (ya escritas) con su comentario precedente
  - Declaraciones de wrappers en headers con // Comentario descriptivo
  - Anotaciones especiales tipo // @LuaModule: smw.physics

Genera un archivo Markdown (API_CATALOG.md) listo para consultar por modders.

Uso:
    python generate_api_docs.py [directorio_src] [salida.md]
"""

import re
import sys
from pathlib import Path


# ---------------------------------------------------------------------------
# Configuración
# ---------------------------------------------------------------------------

DEFAULT_SRC = Path(__file__).resolve().parent.parent / "src"
DEFAULT_OUT = Path(__file__).resolve().parent.parent / "src" / "API_CATALOG.md"

# Archivos que contienen bindings o wrappers expuestos a Lua
SOURCE_FILES = [
    "lua_script_engine.cpp",
    "entity_manager.cpp",
    "entity_manager.h",
    "level_collision.h",
    "level_collision.cpp",
    "audio_manager.h",
    "audio_manager.cpp",
    "sdl_audio_backend.h",
    "sdl_audio_backend.cpp",
    "event_system.h",
    "event_system.cpp",
    "player.h",
    "game.h",
    "game_flags.h",
    "misc_state.h",
    "mirror.h",
    "timers.h",
    "variables.h",
    "io.h",
    "hybrid_render_backend.h",
    "render_manager.h",
    "mod_loader.h",
    "mod_loader.cpp",
]

# Módulos conocidos y sus archivos fuente (para agrupar la documentación)
MODULES = {
    "smw.*": ["lua_script_engine.cpp"],
    "smw.game.*": ["game.h", "game_flags.h"],
    "smw.timers.*": ["timers.h"],
    "smw.misc.*": ["misc_state.h"],
    "smw.mirror.*": ["mirror.h"],
    "smw.events.*": ["event_system.h", "event_system.cpp"],
    "smw.player.*": ["player.h"],
    "smw.level.*": ["level_collision.h", "level_collision.cpp"],
    "smw.audio.*": ["audio_manager.h", "sdl_audio_backend.h"],
    "smw.gfx.*": ["hybrid_render_backend.h", "render_manager.h"],
    "smw.input.*": ["io.h"],
    "smw.ram.*": ["variables.h"],
    "smw.entities.*": ["entity_manager.h", "entity_manager.cpp"],
    "smw.component.*": ["entity_manager.h"],
    "smw.animations.*": ["lua_script_engine.cpp"],
    "smw.camera.*": ["mirror.h"],
    "smw.physics.*": ["entity_manager.h", "entity_manager.cpp"],
    "smw.save.*": ["lua_script_engine.cpp"],
    "smw.mods.*": ["mod_loader.h", "mod_loader.cpp"],
    "smw.menu.*": ["menu_engine.h"],
}


def extract_bindings_from_cpp(file_path: Path) -> list[dict]:
    """
    Extrae funciones Lua_* de un archivo .cpp y su comentario descriptivo inmediato anterior.
    """
    bindings = []
    text = file_path.read_text(encoding="utf-8", errors="ignore")
    lines = text.splitlines()

    i = 0
    while i < len(lines):
        line = lines[i]
        m = re.match(r'\s*int\s+(Lua_\w+)\s*\(lua_State\*\s*L\)\s*\{', line)
        if m:
            func_name = m.group(1)
            # Buscar comentario de una o dos líneas justo arriba
            desc = ""
            j = i - 1
            comment_lines = []
            while j >= 0:
                stripped = lines[j].strip()
                if stripped.startswith("//"):
                    comment_lines.insert(0, stripped[2:].strip())
                    j -= 1
                elif stripped == "":
                    j -= 1
                else:
                    break
            if comment_lines:
                desc = " | ".join(comment_lines)
            bindings.append({
                "name": func_name,
                "description": desc,
                "file": file_path.name,
                "line": i + 1,
            })
        i += 1
    return bindings


def extract_lua_module_calls(file_path: Path) -> list[dict]:
    """
    Busca llamadas a lua_setfield(L_, -2, "modulo") para saber qué módulos se registran.
    """
    modules = []
    text = file_path.read_text(encoding="utf-8", errors="ignore")
    for m in re.finditer(r'lua_setfield\(L_,\s*-2,\s*"([^"]+)"\)', text):
        modules.append({"name": m.group(1), "file": file_path.name})
    return modules


def generate_markdown(src_dir: Path, out_file: Path) -> str:
    all_bindings = []
    for fname in SOURCE_FILES:
        fpath = src_dir / fname
        if fpath.exists():
            all_bindings.extend(extract_bindings_from_cpp(fpath))

    # Agrupar por módulo aproximado (heurística por nombre de función)
    def guess_module(binding: dict) -> str:
        n = binding["name"]
        if n.startswith("Lua_Game"):
            return "smw.game.*"
        if n.startswith("Lua_Timer"):
            return "smw.timers.*"
        if n.startswith("Lua_Misc"):
            return "smw.misc.*"
        if n.startswith("Lua_GameFlags"):
            return "smw.game_flags.*"
        if n.startswith("Lua_Mirror"):
            return "smw.mirror.*"
        if n.startswith("Lua_Player"):
            return "smw.player.*"
        if n.startswith("Lua_Level"):
            return "smw.level.*"
        if n.startswith("Lua_Audio"):
            return "smw.audio.*"
        if n.startswith("Lua_Gfx"):
            return "smw.gfx.*"
        if n.startswith("Lua_Input"):
            return "smw.input.*"
        if n.startswith("Lua_Ram"):
            return "smw.ram.*"
        if n.startswith("Lua_Entities"):
            return "smw.entities.*"
        if n.startswith("Lua_Component"):
            return "smw.component.*"
        if n.startswith("Lua_Animations"):
            return "smw.animations.*"
        if n.startswith("Lua_Camera"):
            return "smw.camera.*"
        if n.startswith("Lua_Physics"):
            return "smw.physics.*"
        if n.startswith("Lua_Scene"):
            return "smw.scene.*"
        if n.startswith("Lua_Mods"):
            return "smw.mods.*"
        if n.startswith("Lua_Menu"):
            return "smw.menu.*"
        if n.startswith("Lua_Save"):
            return "smw.save.*"
        if n.startswith("Lua_Events"):
            return "smw.events.*"
        if n in ("Lua_Log", "Lua_GetFrame", "Lua_GetGameMode", "Lua_GetLoadedMods", "Lua_On"):
            return "smw.*"
        return "smw.*"

    grouped: dict[str, list[dict]] = {}
    for b in all_bindings:
        mod = guess_module(b)
        grouped.setdefault(mod, []).append(b)

    lines = []
    lines.append("# API Lua — SMW PC Port (generado automáticamente)")
    lines.append("")
    lines.append("Este documento fue generado por `tools/generate_api_docs.py` a partir de los")
    lines.append("comentarios y funciones `Lua_*` en el código C++. No editar manualmente.")
    lines.append("")
    lines.append("## Módulos y funciones")
    lines.append("")

    for mod in sorted(grouped.keys()):
        lines.append(f"### {mod}")
        lines.append("")
        lines.append("| Función C++ | Descripción | Archivo | Línea |")
        lines.append("|---|---|---|---|")
        for b in sorted(grouped[mod], key=lambda x: x["name"]):
            lines.append(
                f"| `{b['name']}` | {b['description']} | `{b['file']}` | {b['line']} |"
            )
        lines.append("")

    lines.append("## Notas")
    lines.append("- Las funciones `Lua_*` son los bindings C++ → Lua.")
    lines.append("- Cada binding se registra en `RegisterApi()` dentro de `lua_script_engine.cpp`.")
    lines.append("- Los módulos se organizan como `smw.<nombre>` en la VM de Lua 5.4.")
    lines.append("")

    out_file.write_text("\n".join(lines), encoding="utf-8")
    total = sum(len(v) for v in grouped.values())
    return "\n".join(lines), total


if __name__ == "__main__":
    src = Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT_SRC
    out = Path(sys.argv[2]) if len(sys.argv) > 2 else DEFAULT_OUT
    content, total = generate_markdown(src, out)
    print(f"Documentación generada en: {out}")
    print(f"Bindings encontrados: {total}")
