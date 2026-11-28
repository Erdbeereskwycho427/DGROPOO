# 09. Lluvia, huesos, ritual y final

[Volver al índice](00_INICIO.md)

## Qué se aprovechó de la plantilla

La descarga inicial era una copia de master y no contenía los archivos de las ramas de lluvia. Se consultó el repositorio original y se adaptó la idea de `feature/rainSystem`: gotas dibujadas como líneas.

[Clima.h](../../Juego/Clima.h) y [Clima.cpp](../../Juego/Clima.cpp) separan dos tareas. Clima decide cuándo llueve; Lluvia actualiza y dibuja las gotas. Los shaders `lluvia.vsgl` y `lluvia.fsgl` provienen de esa rama. Se ajustó el movimiento para usar segundos y seguir la región del jugador.

## El ciclo de tiempo

Cada ciclo dura 105 segundos: 60 secos y 45 con lluvia. `std::fmod(tiempo,105)` devuelve el lugar dentro del ciclo. Si es al menos 60, `llueve()` responde true.

No se necesita reiniciar el contador continuamente. Por ejemplo, el segundo 110 corresponde al segundo 5 del siguiente ciclo.

Lluvia administra 750 gotas, cada una formada por un segmento. Actualiza las posiciones y usa transparencia al dibujarlas. La profundidad del escenario oculta gotas que quedan detrás de geometría; no se implementó una simulación meteorológica completa ni un sistema de barro.

Si cambias los tiempos, revisa juntos el total 105 y el límite seco 60. Modificar solo uno puede hacer que el contador y el estado no coincidan.

## Cómo conecta con las cajas

La decisión de entregar un hueso consulta `clima.llueve()` **cuando rompes la caja**. Una caja puede estar colocada desde tiempo seco y entregar un hueso si la rompes durante la lluvia.

Los huesos se cuentan como unidades en inventario. El juego limita el total entre guardados y colocados a seis. No está asignando repetidamente una pieza física al azar que pueda impedir completar la colección.

## Construir el esqueleto

Al acercarte al altar a menos de seis unidades aparece su acción con E. Cada pulsación gasta un hueso y activa una de las seis piezas preparadas, siguiendo su orden anatómico.

Las piezas ya comparten transformación para formar el esqueleto. No tienes que colocarlas libremente ni resolver un rompecabezas de rotación. Su geometría no usa una caja gigante que encierre al jugador.

Al colocar la sexta pieza empieza una espera de cuatro segundos. Luego se ocultan las piezas separadas y aparece el modelo completo del dragón. No se fusionan mallas en tiempo real: se cambia qué modelos están activos.

## El jefe

`JefeFinal`, en Partida.h, guarda estado y salud. Su comportamiento se coordina en `actualizarJefe()`.

| Regla | Valor |
|---|---:|
| Vida | 600 |
| Velocidad de aproximación | 2.8 unidades/s |
| Distancia de persecución | Hasta 65 |
| Distancia de parada | 2.6 |
| Alcance de ataque | 3.8 |
| Daño / pausa | 20 / 1.5 s |

El dragón utiliza el modelo completo que tenías preparado. Su movimiento actual traslada y gira ese modelo; no se añadió una animación esquelética nueva de alas o mordida.

Los ataques del jugador utilizan el daño del arma. Si la vida del dragón llega a cero, se marca `ganada`, se oculta el jefe, se retiran los zombis y dejan de producirse nuevas apariciones. El texto muestra la victoria.

## R reinicia el estado

R devuelve vida y posición del jugador, limpia inventario y carne, restablece zombis iniciales, cajas, clima, defensas, piezas del altar y estado del jefe. No destruye y vuelve a importar todos los GLB.

La lógica se divide entre `Scenario::reiniciarCombate()` —jugador, modelos recogibles y enemigos— y `Partida::reiniciar()` —sistemas del mundo y objetivo—. Aunque el primer nombre venga de una etapa anterior, actualmente participa en reiniciar toda la partida.
