# Evidencia del patrón de intercalado en la práctica 3

**Imagen analizada** · `practica_3.png`

Para cada píxel se calculó `D = máximo(B, G, R) − mínimo(B, G, R)`. El promedio de cada grupo se obtuvo dividiendo la suma de sus valores de `D` entre la cantidad de píxeles del grupo.

| Hipótesis | Promedio de D en pares | Promedio de D en impares | Diferencia absoluta |
| --- | ---: | ---: | ---: |
| Columnas alternas | 26,1190 | 26,2203 | 0,1013 |
| Filas alternas | 26,2203 | 26,1190 | 0,1013 |
| Tablero | 0 | 52,3393 | 52,3393 |

Cada grupo tenía **57 600 píxeles**. En el tablero, la suma de `D` fue **0** en el grupo par y **3 014 742** en el impar. Por columnas, las sumas fueron **1 504 454** en las pares y **1 510 288** en las impares. Por filas, fueron **1 510 288** en las pares y **1 504 454** en las impares.

## Interpretación

Las diferencias pequeñas permiten descartar la alternancia por filas o por columnas para esta imagen. Al agrupar por la paridad de `i + j`, los promedios se separan claramente. Como `D` es siempre mayor o igual que cero, el promedio de cero indica que todos los píxeles del grupo par del tablero tienen sus tres canales iguales.

Al copiar los píxeles de cada grupo a la posición `(i, j / 2)` se pudo leer **SOBEL** en el grupo par y **7365** en el canal rojo del grupo impar.

- [Captura de SOBEL](Imagen%20Pares%20Realzada%20Tablero_screenshot_30.11.2026.png)
- [Captura de 7365](Imagen%20Rojo%20Realzada_screenshot_30.11.2026.png)
