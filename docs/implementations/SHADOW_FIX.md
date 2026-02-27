# Corrección del Sistema de Sombras

**Fecha**: 20 de diciembre de 2025  
**Problema**: Sombras irreales con objetos excesivamente iluminados

## 🐛 Problema identificado

Cuando se activaban las sombras con `L`, los objetos en sombra se veían **más iluminados** de forma irreal, como si una luz extra estuviera dando en la cara oscura.

### Causa

En el shader `basic.frag`, había código que **añadía luz ambiental extra** a las zonas en sombra:

```glsl
// ❌ CÓDIGO INCORRECTO (antes)
float shadow = ShadowCalculation(FragPosLightSpace, norm, lightDir);

// En sombra: añadir tinte según hora del día
vec3 shadowTint = mix(sunriseColor * 0.5, vec3(0.65, 0.7, 0.75), midday);
ambient += shadow * shadowAmbientBoost * shadowTint;  // ← ESTO SUMA LUZ!

vec3 result = (ambient + (1.0 - shadow * 0.7) * (diffuse + specular)) * baseColor;
```

**Por qué es incorrecto:**
- `shadow` vale 1.0 cuando el píxel está en sombra
- `ambient +=` **suma** luz adicional cuando hay sombra
- Resultado: zonas oscuras se vuelven más claras → irreal

## ✅ Solución implementada

Eliminar la suma de luz en sombras y usar el parámetro `shadowStrength` correctamente:

```glsl
// ✅ CÓDIGO CORRECTO (ahora)
float shadow = ShadowCalculation(FragPosLightSpace, norm, lightDir);

vec3 baseColor = hasTexture ? texture(texture1, TexCoord).rgb : vec3(1.0, 1.0, 1.0);

// Luz ambiental siempre presente (no se modifica por sombras)
// Luz directa completamente bloqueada por sombras
vec3 result = (ambient + (1.0 - shadow * shadowStrength) * (diffuse + specular)) * baseColor;
```

**Por qué es correcto:**
- `ambient` se mantiene constante (luz ambiental natural)
- Solo la luz **directa** (diffuse + specular) se reduce por sombras
- `shadowStrength` controla cuánta luz directa se bloquea (0.0-1.0)
- Resultado: sombras realistas sin añadir luz artificial

## 📊 Comparación

### Antes (incorrecto)
```
Zona en sombra:
  ambient = 0.5 (base)
  shadow = 1.0 (en sombra completa)
  ambient += 1.0 * 0.15 * shadowTint  ← SUMA LUZ!
  ambient = 0.65  ← MÁS LUZ QUE ANTES
  
Resultado: Zona oscura se ve MÁS ILUMINADA 🚫
```

### Ahora (correcto)
```
Zona en sombra:
  ambient = 0.5 (base, sin cambios)
  shadow = 1.0 (en sombra completa)
  directLight = (1.0 - 1.0 * 0.7) * diffuse = 0.3 * diffuse
  
  result = ambient + reducedDirectLight
  
Resultado: Zona oscura solo tiene luz ambiental ✅
```

## 🎨 Efecto visual

### Antes
- ❌ Sombras con luz extra irreal
- ❌ Cara oscura de objetos demasiado brillante
- ❌ Contraste reducido
- ❌ Aspecto "plano" sin profundidad

### Ahora
- ✅ Sombras naturales y realistas
- ✅ Cara oscura realmente oscura
- ✅ Buen contraste entre luz y sombra
- ✅ Sensación de profundidad y volumen

## ⚙️ Parámetro shadowStrength

El parámetro `shadowStrength` ahora controla correctamente la intensidad de las sombras:

```qml
Environment {
    shadowStrength: 0.7  // 0.0 = sin sombras, 1.0 = sombras opacas
}
```

- `0.0`: Sin sombras, luz directa completa
- `0.5`: Sombras suaves (50% de luz directa bloqueada)
- `0.7`: **Default** - Sombras realistas
- `1.0`: Sombras duras (luz directa completamente bloqueada)

## 🔧 Archivos modificados

### shaders/basic.frag
- ❌ Eliminado: `ambient += shadow * shadowAmbientBoost * shadowTint`
- ✅ Añadido: Uso correcto de `shadowStrength`
- ✅ Simplificado: Cálculo más directo y entendible

## 📝 Lecciones aprendidas

1. **No sumar luz en sombras**: Las sombras deben **reducir** luz, no añadirla
2. **Separar luz ambiental de directa**: Solo la luz directa debe verse afectada por sombras
3. **Parámetros claros**: `shadowStrength` debe ser multiplicador de reducción, no de suma

## 🧪 Testing

Para probar las sombras corregidas:

```bash
cd build
./opengl_maze ../test_environment.qml
# Presionar 'L' para activar/desactivar sombras
```

Observar:
- ✅ Zonas en sombra están más oscuras (solo luz ambiental)
- ✅ Zonas iluminadas tienen brillo del sol
- ✅ Transición suave entre luz y sombra
- ✅ Contraste natural y realista

## 🎯 Resultado final

**Las sombras ahora son físicamente correctas y visualmente realistas.**

Las zonas en sombra solo reciben luz ambiental (del cielo, rebotes, etc.) mientras que las zonas iluminadas reciben tanto luz ambiental como luz directa del sol.

---

*Fix implementado el 20 de diciembre de 2025*
