# 06. Cajas amarillas, aleatoriedad y recogida

[Volver al índice](00_INICIO.md)

## Qué existe actualmente en el suelo

Los materiales y el bate se obtienen en cajas. Ya no se colocan como objetos sueltos al inicio. La roca independiente fue retirada del runtime y del inventario de recursos; las rocas de la cueva son parte de su estructura.

Knuckles es un caso especial: aparece dentro de la cueva y se recoge con E. La carne aparece al matar zombis y también se recoge con E.

## Las cajas

`CajaLoot`, declarada en [Partida.h](../../Juego/Partida.h), relaciona un modelo con su lugar y su espera. `defensa == -1` indica una caja del mapa. Otro valor identifica la torreta que la produce.

Hay **16 puntos del mapa** y hasta **2 cajas de torreta**. Las primeras esperan 12 segundos después de romperse; las de torreta, 18. Una torreta no acumula cajas: mientras su caja siga activa, no genera otra.

Al finalizar la espera, `reaparecer()` comprueba ocupación. Si estás cerca, hay un zombi en el punto o se superpone con una estructura, la caja espera. El temporizador cumplido no obliga a materializarla dentro de alguien.

Una caja se rompe con un golpe válido. El premio se aplica directamente; no aparece otro montón de materiales que tengas que perseguir por el piso.

## Cómo sale el premio

`Partida::premio()` prepara una lista de opciones. En tiempo seco contiene madera, metal, comida y el bate si aún no lo posees. Knuckles no se agrega porque es exclusivo de la cueva.

Durante la lluvia, antes de elegir el premio normal, existe una posibilidad de 1 entre 3 de obtener un hueso si todavía faltan piezas. Se cuenta lo que llevas más lo colocado en el altar, por lo que no salen huesos sobrantes después de completar seis.

`std::mt19937` genera números pseudoaleatorios. `reiniciar()` lo inicializa con `std::random_device`, así que las partidas no están obligadas a repetir la misma secuencia. Una selección aleatoria puede repetir resultados: varias cajas con metal no significan que el sistema esté roto.

`Partida::otorgar()` aplica lo elegido:

- Madera o metal: entre **3 y 6 unidades**.
- Comida/carne: **5 puntos de curación**; no se guarda una cantidad oculta para consumir después.
- Bate: posesión única, disponible para equipar y excluido de premios posteriores.
- Hueso: una pieza, únicamente si está lloviendo y el total es menor que seis.

Cambiar la lista de premios y cambiar lo que hace un premio son tareas diferentes. La primera está en `premio()`; la segunda, en `otorgar()`.

## Knuckles y Recolectable

[Recolectable.h](../../Juego/Recolectable.h) guarda un puntero al modelo de Knuckles, su tipo y un reloj. Al recogerlo lo agrega/equipa, lo oculta y empieza una espera de 25 segundos.

Puede reaparecer aunque ya lo poseas. Si estás ocupando su punto, espera a que te apartes. Recogerlo de nuevo vuelve a equiparlo y el inventario conserva una sola posesión.

La búsqueda de objetos fijos usa `puntoCercano()`: calcula un punto de su caja, en lugar de exigir que estés junto a un origen que podría quedar lejos de la malla. Después comprueba dirección y paredes. No es una selección exacta por triángulos.

`Scene` sigue guardando la dirección del modelo, así que recoger no hace `delete`: desactiva. Esta regla permite reapariciones sin dejar punteros inválidos.


## Giro visual de las cajas

Las cajas activas giran 45 grados por segundo: una vuelta cada ocho segundos.
El giro se calcula con el tiempo transcurrido y no requiere animación de Blender.
La colisión se mantiene fija para no empujar al personaje al girar las esquinas.
Este giro no cambia sus posiciones: la fila de posiciones aleatorias de la rúbrica sigue pendiente.
