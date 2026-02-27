# Test: Rotación de Hijos Alrededor del Origen del Container

## Archivo de Prueba
`test_container_rotation.qml`

## Objetivo
Demostrar visualmente que los elementos hijos de un `Container` rotan alrededor del origen (0,0,0) del Container padre, no alrededor de sus propios centros.

## Ejemplos en el Archivo

### Ejemplo 1: Cruz SIN Container (Referencia)
**Ubicación:** (5, 5, 0)
**Rotación:** Ninguna

Una cruz simple en el plano horizontal:
- Centro: Columna en (5, 5, 0)
- Brazo derecho: Beam en (7, 5, 0.25) - va hacia +X
- Brazo superior: Beam en (5, 7, 0.25) - va hacia +Y

Esta es la **referencia sin rotación**.

---

### Ejemplo 2: Container rotado en Z (45°)
**Ubicación:** (15, 5, 0)
**Rotación:** rotZ = 45°

**Lo que debe verse:**
- El Container está en (15, 5, 0)
- Los hijos tienen coordenadas locales relativas a (0, 0, 0) del Container
- Con rotZ=45°, la cruz debería aparecer rotada 45° en el plano horizontal
- Los brazos que eran horizontal y vertical ahora son diagonales
- La rotación ocurre alrededor del punto (15, 5, 0), no alrededor del centro de cada beam

**Verificación matemática:**
```
Hijo con x=2, y=0 local (brazo derecho)
Con rotZ=45°:
  x_global = 15 + 2*cos(45°) - 0*sin(45°) = 15 + 1.414 = 16.414
  y_global = 5 + 2*sin(45°) + 0*cos(45°) = 5 + 1.414 = 6.414

Hijo con x=0, y=2 local (brazo superior)  
Con rotZ=45°:
  x_global = 15 + 0*cos(45°) - 2*sin(45°) = 15 - 1.414 = 13.586
  y_global = 5 + 0*sin(45°) + 2*cos(45°) = 5 + 1.414 = 6.414
```

---

### Ejemplo 3: Container rotado en Y (45°)
**Ubicación:** (5, 15, 0)
**Rotación:** rotY = 45°

**Lo que debe verse:**
- Los elementos en el eje +X local del Container se levantan en Z
- Los elementos en el eje -X local del Container se hunden en Z
- Los elementos en el eje Y permanecen en el plano horizontal
- Forma una "V" cuando se ve desde el lado

**Verificación:**
```
Hijo con x=2, z=0.25 local
Con rotY=45°:
  x_global = 5 + 2*cos(45°) + 0.25*sin(45°) ≈ 5 + 1.414 + 0.177 = 6.591
  z_global = 0 - 2*sin(45°) + 0.25*cos(45°) ≈ -1.414 + 0.177 = -1.237

La punta del beam está más baja en Z que su base!
```

---

### Ejemplo 4: Container rotado en X (45°)
**Ubicación:** (15, 15, 0)
**Rotación:** rotX = 45°

**Lo que debe verse:**
- Los elementos en el eje +Y local se levantan en Z
- Los elementos en el eje -Y local se hunden en Z  
- Los elementos en el eje X permanecen horizontales
- Forma una "V" cuando se ve desde el frente

---

### Ejemplo 5: Rotación de 90° (Más Obvio)
**Ubicación:** (10, 10, 3)
**Rotación:** rotZ = 90°

**Lo que debe verse:**
- Un beam que está en +X local (x=3) aparece en +Y global
- Un beam que está en +Y local (y=3) aparece en -X global
- Los ejes locales del Container están rotados 90° respecto a los globales
- Es completamente obvio que rotan alrededor del origen del Container

**Verificación:**
```
Con rotZ=90°:
  El eje +X local se convierte en +Y global
  El eje +Y local se convierte en -X global

Hijo con x=3, y=0 local:
  x_global = 10 + 3*cos(90°) - 0*sin(90°) = 10 + 0 = 10
  y_global = 10 + 3*sin(90°) + 0*cos(90°) = 10 + 3 = 13
  ¡Está en Y=13 cuando localmente está en X=3!
```

## Conclusión

Si los hijos rotaran alrededor de sus propios centros:
- ❌ Los beams girarían sobre sí mismos pero permanecerían en sus posiciones originales
- ❌ La estructura mantendría su forma general

Pero lo que realmente sucede:
- ✅ Los hijos **orbitan** alrededor del origen (0,0,0) del Container
- ✅ Sus posiciones cambian según la rotación del Container
- ✅ La estructura completa se transforma como un grupo rígido

## Cómo Verificar

1. Ejecuta: `./build/opengl_maze test_container_rotation.qml`
2. Mira el Ejemplo 5 (está en altura z=3 para verlo mejor)
3. Observa que los beams forman una cruz orientada en 90°
4. El beam que debería ir hacia la derecha (+X) va hacia arriba (+Y)
5. Esto prueba que están rotando alrededor del punto (10, 10, 3), no alrededor de sí mismos

## Output Esperado en Consola

```
Container rotado en Z=45°:
Column created at local (0, 0, 0.25), global (15, 5, 0.25)
Beam created at local (2, 0, 0.25), global (16.414, 6.414, 0.25)
Beam created at local (0, 2, 0.25), global (13.586, 6.414, 0.25)
```

Las coordenadas globales muestran claramente que los hijos se transforman.
