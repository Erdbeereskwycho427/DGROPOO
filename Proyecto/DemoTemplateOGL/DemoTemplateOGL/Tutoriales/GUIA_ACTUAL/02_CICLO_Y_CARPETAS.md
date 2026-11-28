# 02. Qué ocurre al ejecutar y qué se repite

[Volver al índice](00_INICIO.md)

## El arranque

En Windows, [DemoTemplateOGL.cpp](../../DemoTemplateOGL.cpp) empieza en `wWinMain`. Prepara la ventana y OpenGL, y llama a `startGameEngine()`.

`startGameEngine()` crea la cámara y carga el modelo de Negan. Ajusta su altura a 4.5 y la cámara a la altura de sus ojos. Después construye un `Scenario`, sitúa al jugador sobre el terreno y entra al bucle principal.

El constructor de [Scenario](../../Scenario.cpp) llama a `InitGraph()`. Ahí se crean cielo, terreno, modelos, zombis, textos, mano e inventario de objetos recogibles. También se crea Partida, que prepara árboles, carne, isla, defensas y cajas.

**Cargar sucede al iniciar.** No se vuelve a importar el modelo de un zombi cada vez que camina o reaparece.

## El ciclo que se repite cada cuadro

```text
Leer mensajes de ventana y calcular deltaTime
    -> checkInput: leer controles y proponer movimiento
    -> Scenario::update: actualizar reglas y colisiones
    -> Scenario::Render: dibujar el resultado
    -> swapBuffers: mostrar el cuadro terminado
    -> repetir
```

`deltaTime` es el tiempo transcurrido desde el cuadro anterior. La plantilla lo entrega en milisegundos. Nuestro código suele dividirlo entre 1000 para trabajar en segundos.

Si la velocidad es 3.2 unidades por segundo y pasan 0.05 segundos, el avance propuesto es `3.2 * 0.05`, es decir, 0.16 unidades. El límite de 0.05 evita saltos enormes después de un cuadro muy lento.

## Qué coordina Scenario::update()

Revisa R, las teclas para equipar, E y el ataque. Pide a Scene que resuelva el movimiento. Actualiza la mano y aplica daño si acaba de ocurrir el contacto. Luego actualiza los enemigos, las reapariciones de recogibles y los sistemas de Partida. Finalmente actualiza los textos si cambiaron sus valores.

Los enemigos proponen su siguiente posición con `setNextTranslate()`. El motor la revisa en su actualización; no deben teletransportarse directamente con `setTranslate()` mientras persiguen. Esta separación permite rechazar un movimiento que atraviesa una pared.

## Qué dibuja Render()

Cielo, terreno, modelos y efectos del escenario. Partida dibuja agua, trazos de torretas y lluvia. Después se dibuja la mano en primera persona y al final los textos.

Una regla de vida no debería colocarse en `Draw()`: dibujar una cosa dos veces no tendría que causar dos ataques. Por eso los golpes y sus temporizadores se resuelven en las actualizaciones.

## Qué lista tiene cada cosa

`ourModel` contiene los modelos del mundo y sus cajas de estructura. `enemigos` identifica cuáles de esos modelos tienen comportamiento de zombi. `recogibles` relaciona modelos con acciones de recogida; actualmente su objeto fijo es Knuckles. La carne se administra aparte en Partida.

Partida conserva listas de cajas, defensas y carne. Guarda referencias a los modelos del mundo, cuya limpieza sigue perteneciendo a Scenario. La mano tiene sus propios modelos visuales; no se agregan como obstáculos del escenario.

## Modelo activo no significa modelo recién creado

`setActive(false)` oculta un modelo y lo excluye de las colisiones normales. No lo destruye. Para una caja que reaparece basta con reactivarla después; para un zombi reutilizamos una de las seis instancias preparadas.

Este patrón se repite mucho: **crear una vez -> actualizar muchas veces -> ocultar/reactivar cuando corresponda -> liberar al cerrar**.
