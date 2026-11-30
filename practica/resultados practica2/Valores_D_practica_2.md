# Evidencia del patrón de intercalado en la práctica 2

**Imagen analizada** · `practica_2.png`

Para cada píxel se calculó `D = máximo(B, G, R) − mínimo(B, G, R)`. El promedio de cada grupo se obtuvo dividiendo la suma de sus valores de `D` entre la cantidad de píxeles del grupo.

| Hipótesis | Promedio de D en pares | Promedio de D en impares | Diferencia absoluta |
| --- | ---: | ---: | ---: |
| Columnas alternas | 26,1875 | 26,2891 | 0,1016 |
| Filas alternas | 0 | 52,4766 | 52,4766 |

Cada grupo tenía **57 600 píxeles**. Por filas, las sumas de `D` fueron **0** en las pares y **3 022 651** en las impares. Por columnas, fueron **1 508 399** en las pares y **1 514 252** en las impares.

## Interpretación

La diferencia entre los promedios respalda la hipótesis de filas alternas. Como `D` es siempre mayor o igual que cero, el promedio de cero indica que todos los píxeles de las filas pares tienen sus tres canales iguales. Los promedios casi iguales de las columnas pares e impares permiten descartar la alternancia por columnas para esta imagen.

La separación por filas permitió leer **CANNY** en las filas pares y **2093** en el canal rojo de las impares.

- [Captura de CANNY](Imagen%20Pares%20Realzada_screenshot_29.11.2026.png)
- [Captura de 2093](Imagen%20Rojo%20Realzada_screenshot_29.11.2026.png)
