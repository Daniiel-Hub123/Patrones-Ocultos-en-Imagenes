# Evidencia del patrón de intercalado en la práctica 1

**Imagen analizada** · `practica_1.png`

Para cada píxel se calculó `D = máximo(B, G, R) − mínimo(B, G, R)`. El promedio de cada grupo se obtuvo dividiendo la suma de sus valores de `D` entre la cantidad de píxeles del grupo.

| Hipótesis | Promedio de D en pares | Promedio de D en impares | Diferencia absoluta |
| --- | ---: | ---: | ---: |
| Columnas alternas | 0 | 52,2495 | 52,2495 |
| Filas alternas | 26,1588 | 26,0907 | 0,0681 |

Cada grupo de columnas contenía **57 600 píxeles**. La suma de `D` fue **0** en las columnas pares y **3 009 571** en las impares.

## Interpretación

La diferencia entre los promedios respalda la hipótesis de columnas alternas. Como `D` es siempre mayor o igual que cero, el promedio de cero indica que todos los píxeles de las columnas pares tienen sus tres canales iguales. Los promedios casi iguales de las filas pares e impares permiten descartar la alternancia por filas para esta imagen.

La separación por columnas permitió leer **PIXEL** en las columnas pares y **4817** en el canal rojo de las impares.

- [Captura de PIXEL](Imagen%20Pares%20Realzada_screenshot_29.11.2026.png)
- [Captura de 4817](Imagen%20Rojo%20Realzada_screenshot_29.11.2026.png)
