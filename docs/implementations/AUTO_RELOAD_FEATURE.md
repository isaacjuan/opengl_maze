# Auto-Reload Feature / Función de Recarga Automática

## Descripción / Description

El sistema ahora detecta automáticamente cuando el archivo QML cargado ha sido modificado y lo recarga sin necesidad de reiniciar la aplicación.

The system now automatically detects when the loaded QML file has been modified and reloads it without needing to restart the application.

## Cómo Funciona / How It Works

### Detección de Cambios / Change Detection

El sistema verifica el tiempo de modificación del archivo cada 0.5 segundos usando la función `stat()` de POSIX.

The system checks the file modification time every 0.5 seconds using the POSIX `stat()` function.

### Proceso de Recarga / Reload Process

1. **Detección**: Cada 0.5 segundos, el main loop verifica si el archivo actual ha cambiado
2. **Señalización**: Si se detecta un cambio, se activa la flag `g_needsReload`
3. **Recarga Segura**: En el siguiente frame, el modelo se recarga de forma segura
4. **Notificación**: Se muestra un mensaje en la consola indicando la recarga

1. **Detection**: Every 0.5 seconds, the main loop checks if the current file has changed
2. **Signaling**: If a change is detected, the `g_needsReload` flag is activated
3. **Safe Reload**: On the next frame, the model is safely reloaded
4. **Notification**: A message is shown in the console indicating the reload

## Mensajes de Consola / Console Messages

Cuando se detecta un cambio, verás:
```
=== Archivo modificado detectado, recargando... ===
=== RECARGANDO MODELO QML: [filename] ===
```

When a change is detected, you'll see:
```
=== Archivo modificado detectado, recargando... ===
=== RECARGANDO MODELO QML: [filename] ===
```

## Uso Típico / Typical Usage

1. Ejecuta la aplicación con un archivo QML:
   ```bash
   ./build/opengl_maze structure_textures.qml
   ```

2. Abre el archivo QML en tu editor favorito

3. Haz cambios (mover objetos, cambiar colores, agregar elementos, etc.)

4. Guarda el archivo

5. La aplicación detectará el cambio automáticamente y recargará la escena

## Ventajas / Advantages

- ✅ **Desarrollo Iterativo**: Puedes ver los cambios inmediatamente sin reiniciar
- ✅ **Sin Pérdida de Estado**: La cámara y otras configuraciones se mantienen
- ✅ **Eficiente**: Solo verifica cambios cada 0.5 segundos (bajo overhead)
- ✅ **Seguro**: La recarga ocurre en un punto seguro del render loop

- ✅ **Iterative Development**: You can see changes immediately without restarting
- ✅ **No State Loss**: Camera and other settings are preserved
- ✅ **Efficient**: Only checks for changes every 0.5 seconds (low overhead)
- ✅ **Safe**: Reloading happens at a safe point in the render loop

## Implementación Técnica / Technical Implementation

### Archivos Modificados / Modified Files

- `src/main.cpp`: 
  - Agregadas includes: `<sys/stat.h>`, `<unistd.h>`
  - Variables globales: `g_lastModTime`, `g_timeSinceLastCheck`
  - Nueva función: `checkFileModified()`
  - Integración en el main loop

### Variables Globales / Global Variables

```cpp
time_t g_lastModTime = 0;              // Último tiempo de modificación conocido
float g_timeSinceLastCheck = 0.0f;     // Acumulador de tiempo para verificación
```

### Función de Verificación / Check Function

```cpp
bool checkFileModified(const std::string& filepath) {
    struct stat fileStat;
    if (stat(filepath.c_str(), &fileStat) != 0) {
        return false;  // File doesn't exist or can't be accessed
    }
    
    time_t currentModTime = fileStat.st_mtime;
    
    if (g_lastModTime == 0) {
        g_lastModTime = currentModTime;  // Primera verificación
        return false;
    }
    
    if (currentModTime > g_lastModTime) {
        g_lastModTime = currentModTime;
        return true;  // Archivo modificado!
    }
    
    return false;
}
```

### Integración en Main Loop / Main Loop Integration

```cpp
// Check for file modifications every 0.5 seconds
g_timeSinceLastCheck += deltaTime;
if (g_timeSinceLastCheck >= 0.5f) {
    g_timeSinceLastCheck = 0.0f;
    if (checkFileModified(g_currentQMLFile)) {
        std::cout << "=== Archivo modificado detectado, recargando... ===" << std::endl;
        g_needsReload = true;
    }
}
```

## Compatibilidad / Compatibility

- **Linux**: ✅ Usa `stat()` de POSIX
- **macOS**: ✅ Compatible (POSIX)
- **Windows**: ⚠️ Requeriría adaptar a `_stat()` o `GetFileTime()`

## Notas / Notes

- La verificación ocurre cada 0.5 segundos para minimizar overhead
- El sistema es completamente automático, no requiere configuración adicional
- Funciona con cualquier archivo QML cargado, ya sea por línea de comandos o teclas de acceso rápido

- Checking happens every 0.5 seconds to minimize overhead
- The system is completely automatic, requires no additional configuration
- Works with any loaded QML file, whether from command line or hotkeys
