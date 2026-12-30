# Herramientas de generación de API Lua — SMW PC Port

Esta carpeta contiene scripts para acelerar el mantenimiento de la API de scripting
Lua (`smw.*`) sin tener que escribir cada binding a mano.

## `generate_api_docs.py`

Escanea los archivos C++ del proyecto buscando funciones `Lua_*` y sus comentarios
descriptivos, y genera un archivo Markdown (`API_CATALOG.md`) listo para consultar
por modders.

**Uso:**
```bash
python generate_api_docs.py [directorio_src] [salida.md]
```

- `directorio_src`: carpeta que contiene los fuentes C++ (por defecto `../`).
- `salida.md`: ruta del archivo Markdown de salida (por defecto `../API_CATALOG.md`).

## `generate_bindings.py`

Lee un archivo JSON que describe qué funciones C++ exponer a Lua y genera plantillas
de código C++ listas para copiar y pegar en `lua_script_engine.cpp`.

**Uso:**
```bash
python generate_bindings.py <config.json> [salida.cpp]
```

El archivo JSON debe tener esta estructura:

```json
{
  "module": "smw.audio",
  "table_var": "kAudioFuncs",
  "prefix": "Audio",
  "functions": [
    {
      "lua_name": "nombre_en_lua",
      "c_func": "NombreDeFuncionCpp",
      "params": [
        { "name": "param1", "type": "uint8" },
        { "name": "param2", "type": "int32" }
      ],
      "ret": "void"
    }
  ]
}
```

Tipos soportados: `uint8`, `int`, `int32`, `uint16`, `uint32`, `float`, `double`,
`bool`, `const char*`.

**Importante:** el script solo genera plantillas (esqueletos). El desarrollador debe
revisar cada binding, completar la llamada a la función C++ real y verificar que los
tipos de parámetros y retorno coincidan, antes de copiarlo a `lua_script_engine.cpp`.

## Ejemplo

```bash
python generate_bindings.py example_audio_config.json
```

Generará las funciones `Lua_AudioSetSfxVolume`, `Lua_AudioSetMusicVolume`, etc., y el
bloque de registro para `RegisterApi()`.

## Flujo de trabajo recomendado (Fase 4)

1. Agregar la función C++ en el archivo apropiado (ej. `entity_manager.cpp`).
2. Escribir un `config.json` con la descripción de la función.
3. Ejecutar `generate_bindings.py` para obtener la plantilla.
4. Copiar la plantilla a `lua_script_engine.cpp`, completar el cuerpo y registrar en
   `RegisterApi()`.
5. Ejecutar `generate_api_docs.py` para regenerar `API_CATALOG.md`.
