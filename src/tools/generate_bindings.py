#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Generador automático de plantillas de bindings Lua para SMW PC Port.

Lee un archivo JSON que describe qué funciones C++ exponer a Lua y genera:
  1. Las funciones `Lua_*` con plantilla según el tipo de parámetros/retorno
  2. Las entradas para la tabla `k<Modulo>Funcs[]` de `RegisterApi()`
  3. El bloque `lua_setfield` para registrar el módulo

El resultado es código C++ listo para copiar y pegar en `lua_script_engine.cpp`.
El desarrollador debe revisar y completar el cuerpo de cada binding (llamar a la
función C++ real y manejar los argumentos de la pila Lua).

Uso:
    python generate_bindings.py [config.json] [salida.cpp]

Ejemplo de config.json:
{
  "module": "smw.audio",
  "table_var": "kAudioFuncs",
  "functions": [
    { "lua_name": "set_sfx_volume", "c_func": "AudioManager::SetSfxVolume", "params": [{"name":"channel","type":"uint8"},{"name":"volume","type":"uint8"}], "ret": "void" },
    { "lua_name": "pause_music", "c_func": "AudioManager::PauseMusic", "params": [], "ret": "void" }
  ]
}
"""

import json
import sys
from pathlib import Path


# ---------------------------------------------------------------------------
# Mapeo de tipos C++ a lecturas de pila Lua y conversiones
# ---------------------------------------------------------------------------

TYPE_READ = {
    "uint8":    ("luaL_checkinteger(L, {i})", "static_cast<uint8>({expr})"),
    "int":      ("luaL_checkinteger(L, {i})", "static_cast<int>({expr})"),
    "int32":    ("luaL_checkinteger(L, {i})", "static_cast<int32_t>({expr})"),
    "uint16":   ("luaL_checkinteger(L, {i})", "static_cast<uint16_t>({expr})"),
    "uint32":   ("luaL_checkinteger(L, {i})", "static_cast<uint32_t>({expr})"),
    "float":    ("luaL_checknumber(L, {i})", "static_cast<float>({expr})"),
    "double":   ("luaL_checknumber(L, {i})", "static_cast<double>({expr})"),
    "bool":     ("lua_toboolean(L, {i}) != 0", "({expr}) ? true : false"),
    "const char*": ("luaL_checkstring(L, {i})", "{expr}"),
}

TYPE_PUSH = {
    "void":        None,
    "uint8":       "lua_pushinteger(L, static_cast<lua_Integer>({expr}));",
    "int":         "lua_pushinteger(L, static_cast<lua_Integer>({expr}));",
    "int32":       "lua_pushinteger(L, static_cast<lua_Integer>({expr}));",
    "uint16":      "lua_pushinteger(L, static_cast<lua_Integer>({expr}));",
    "uint32":      "lua_pushinteger(L, static_cast<lua_Integer>({expr}));",
    "float":       "lua_pushnumber(L, static_cast<lua_Number>({expr}));",
    "double":      "lua_pushnumber(L, static_cast<lua_Number>({expr}));",
    "bool":        "lua_pushboolean(L, {expr} ? 1 : 0);",
    "const char*": "lua_pushstring(L, {expr});",
}


def read_param(param: dict, index: int) -> str:
    """Genera el código C para leer un parámetro de la pila Lua."""
    ctype = param["type"]
    pname = param["name"]
    read_fmt, cast_fmt = TYPE_READ.get(ctype, ("luaL_checkinteger(L, {i})", "{expr}"))
    read_expr = read_fmt.format(i=index)
    cast_expr = cast_fmt.format(expr=read_expr)
    return f"    {ctype} {pname} = {cast_expr};"


def push_return(ret_type: str, expr: str = "result") -> str | None:
    """Genera el código C para empujar el valor de retorno a la pila Lua."""
    if ret_type == "void":
        return None
    fmt = TYPE_PUSH.get(ret_type, "lua_pushinteger(L, static_cast<lua_Integer>({expr}));")
    return f"    {fmt.format(expr=expr)}"


def generate_binding(func: dict) -> str:
    """Genera una función binding Lua_* completa."""
    lua_name = func["lua_name"]
    c_func = func["c_func"]
    params = func.get("params", [])
    ret = func.get("ret", "void")

    binding_name = f"Lua_{func.get('prefix', 'Api')}_{lua_name}"

    lines = []
    lines.append(f"int {binding_name}(lua_State* L) {{")

    # Leer parámetros
    for idx, param in enumerate(params, start=1):
        lines.append(read_param(param, idx))

    # Llamar a la función C++
    args = ", ".join(p["name"] for p in params)
    if ret == "void":
        lines.append(f"    {c_func}({args});")
        lines.append("    return 0;")
    else:
        lines.append(f"    auto result = {c_func}({args});")
        push = push_return(ret, "result")
        if push:
            lines.append(push)
        lines.append("    return 1;")

    lines.append("}")
    lines.append("")
    return "\n".join(lines)


def generate_table_entry(func: dict) -> str:
    """Genera una entrada para la tabla luaL_Reg."""
    lua_name = func["lua_name"]
    binding_name = f"Lua_{func.get('prefix', 'Api')}_{lua_name}"
    return f'        {{ "{lua_name}", {binding_name} }},'


def generate_register_block(module: str, table_var: str, funcs: list[dict]) -> str:
    """Genera el bloque de registro en RegisterApi()."""
    lines = []
    lines.append(f"    static const luaL_Reg {table_var}[] = {{")
    for f in funcs:
        lines.append(generate_table_entry(f))
    lines.append('        { nullptr, nullptr }')
    lines.append("    };")
    lines.append(f"    lua_newtable(L_);")
    lines.append(f"    luaL_setfuncs(L_, {table_var}, 0);")
    lines.append(f'    lua_setfield(L_, -2, "{module.split(".")[-1]}");')
    lines.append("")
    return "\n".join(lines)


def main():
    if len(sys.argv) < 2:
        print("Uso: python generate_bindings.py <config.json> [salida.cpp]")
        sys.exit(1)

    config_path = Path(sys.argv[1])
    config = json.loads(config_path.read_text(encoding="utf-8"))

    module = config["module"]
    table_var = config.get("table_var", f"k{module.split('.')[-1].capitalize()}Funcs")
    prefix = config.get("prefix", "Api")
    funcs = config.get("functions", [])

    # Agregar prefix a cada función para generar los nombres de binding
    for f in funcs:
        f["prefix"] = prefix

    output_parts = []

    # 1. Funciones binding
    output_parts.append("// ========================================================================")
    output_parts.append(f"// Bindings generados automáticamente para {module}")
    output_parts.append("// ========================================================================")
    output_parts.append("")
    for f in funcs:
        output_parts.append(generate_binding(f))

    # 2. Tabla de registro
    output_parts.append("// Tabla de registro para RegisterApi()")
    output_parts.append(generate_register_block(module, table_var, funcs))

    output = "\n".join(output_parts)

    if len(sys.argv) > 2:
        out_path = Path(sys.argv[2])
        out_path.write_text(output, encoding="utf-8")
        print(f"Plantillas generadas en: {out_path}")
    else:
        print(output)

    print(f"\nFunciones procesadas: {len(funcs)}")
    print("NOTA: Revisar y completar el cuerpo de cada binding antes de compilar.")


if __name__ == "__main__":
    main()
