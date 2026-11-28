# 12. Revisión de la rúbrica de entrega final

[Volver al índice](00_INICIO.md)

Revisión del código actual frente a la imagen de tu lista de cotejo. «Implementado» describe lo que tiene el proyecto; la calificación final depende de la revisión del docente. No equivale a prometer una puntuación.

| Criterio | Valor | Estado y evidencia |
|---|---:|---|
| Terreno y skybox conforme a la propuesta | 5 | **Implementado:** atardecer, terreno adaptado, árboles y zona del ritual. La adecuación estética final es parte de la evaluación. |
| Construcción navegable, colisiones y distinta textura interior/exterior | 5 | **Parcial / por asegurar:** casa y cueva transitables con cajas separadas. La casa tiene varios materiales, pero no se agregó una asignación explícita que diferencie todas las caras interiores de las exteriores. |
| Cuerpo líquido con movimiento de textura | 5 | **Implementado:** canal alrededor del altar, textura animada y ondas; reloj independiente de FPS. |
| Navegación con gamepad | 5 | **Parcial:** existe soporte básico XInput de la plantilla. No se completó ni se verificó una navegación cómoda con mando real para la partida actual. |
| Dos de quince modelos con posición aleatoria | 10 | **Pendiente:** cajas, árboles y puntos de aparición están predefinidos. El contenido aleatorio del loot no satisface esta fila, porque pide posiciones. |
| Cinco objetos animados | 10 | **Implementado en el sentido literal de objetos:** hay más de cinco cajas activas girando, además de zombis y mano. El giro es animación por transformación; no es un clip de Blender. Si se piden cinco modelos distintos, hay que demostrar esa interpretación aparte. |
| Una clase por cada tipo de objeto | 10 | **Parcial / revisar alcance:** existen Jugador, Enemigo, Recolectable, Clima/Lluvia, Estructura, CajaLoot, CarneDrop, Defensa y JefeFinal. Los árboles usan Model; picos y torretas comparten Defensa. No hay clases específicas separadas Arbol, Picos y Torreta. |
| Abstracción, encapsulamiento, herencia y polimorfismo | 20 | **Implementado:** reglas encapsuladas en Jugador/Inventario; abstracción de Scene; herencia de Model; Draw virtual redefinido por tipos como Lluvia. Consulta el capítulo 01. |
| Evento climático | 10 | **Implementado:** ciclo seco/lluvia con gotas y efecto sobre los premios de huesos. |
| Jugabilidad con inicio, objetivo y fin | 20 | **Implementado:** estado inicial, recolección, defensas, seis huesos, ritual, jefe, victoria/muerte y reinicio. No se necesita confundir «inicio» con tener obligatoriamente un menú: aquí existe un comienzo jugable definido. |

## Qué resolver primero

1. **Posiciones aleatorias:** elegir al menos dos modelos y asignarles ubicaciones al azar entre zonas válidas, evitando paredes y al jugador. Lo actual selecciona puntos fijos de manera ordenada.
2. **Texturas interior/exterior:** preparar una diferencia deliberada y fácil de mostrar, por ejemplo paredes interiores con otro material. Tener materiales de piso, piedra y ladrillo no demuestra por sí solo una separación interior/exterior.
3. **Clases por tipo:** si la exigencia es estricta, separar los comportamientos propios de árbol, picos y torreta en clases específicas. En C++, `struct` también es un tipo de clase; el problema no es escribir la palabra struct, sino cuánto representa cada tipo y dónde está su comportamiento.
4. **Gamepad:** completar mapeo y comprobarlo con un mando conectado, incluyendo desplazamiento y cámara. No dar por cumplido algo solo porque existe `GamePadRR.h`.

La columna REQ marca «No» en algunas filas, pero la misma tabla les asigna puntos. No conviene asumir que se pueden omitir y obtener automáticamente esos puntos.

## El giro que acabamos de agregar

En `Partida::actualizar()`, cada caja activa aumenta su ángulo:

```cpp
giro = fmod(anguloActual + 45.0f * segundos, 360.0f);
```

Una vuelta completa tarda ocho segundos. Multiplicar por segundos mantiene la misma velocidad a diferentes FPS. Se actualizan la rotación actual y la siguiente para que Scene no interprete una discrepancia como una propuesta de movimiento.

La caja de colisión conserva su orientación: el giro visual no debe empujar o encerrar al jugador que está cerca. Reiniciar devuelve las cajas a cero grados. Este cambio no requiere abrir Blender ni exportar clips.
