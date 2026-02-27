# Funcionalidad de Exportación PNG

## Descripción
Se ha agregado la capacidad de capturar screenshots en formato PNG del visor 3D.

## Uso
1. Ejecuta la aplicación normalmente
2. Navega a la vista que deseas capturar
3. Presiona la tecla **P** para guardar un screenshot

## Archivos generados
Los screenshots se guardan con el formato:
```
screenshot_YYYYMMDD_HHMMSS.png
```

Por ejemplo: `screenshot_20251214_143022.png`

## Implementación técnica

### Archivos modificados
- `src/main.cpp`: Agregada función `saveScreenshot()` y tecla P para capturar

### Dependencias agregadas
- `stb_image_write.h`: Librería para escribir archivos PNG

### Características
- Captura la resolución actual de la ventana
- Voltea automáticamente la imagen (OpenGL lee de abajo hacia arriba)
- Usa compresión PNG estándar
- Genera nombres de archivo únicos con timestamp

## Teclas de control

### Nuevas teclas
- **P** - Guardar screenshot en PNG

### Teclas existentes
- **WASD** - Mover cámara
- **Alt+Mouse** - Rotar cámara
- **T** - Toggle auto tour
- **F** - Toggle wireframe
- **L** - Toggle sombras
- **1-5** - Cambiar escenas QML
- **R** - Recargar escena actual
- **ESC** - Salir

## Ejemplo de uso

```bash
cd /home/juan/Sync/soporte/opengl_maze
./build/opengl_maze

# Dentro de la aplicación:
# 1. Navega con WASD y Alt+Mouse
# 2. Presiona P para capturar
# 3. El archivo se guarda en el directorio actual
```

## Notas
- Los screenshots se guardan en el directorio desde donde ejecutas el programa
- La calidad de la imagen depende de la resolución de la ventana
- El formato PNG preserva la calidad sin pérdida
