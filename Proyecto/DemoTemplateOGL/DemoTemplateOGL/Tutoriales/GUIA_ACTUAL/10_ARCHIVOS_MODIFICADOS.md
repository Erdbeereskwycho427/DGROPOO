# 10. Qué pertenecía a la plantilla y qué se modificó

[Volver al índice](00_INICIO.md)

No reescribimos todo el motor. La plantilla ya cargaba modelos, dibujaba con OpenGL, tenía cámaras, terreno, agua, texto, controles, gravedad, salto y soporte de animación esquelética. Nuestro trabajo conectó esos elementos con las reglas de tu juego y corrigió problemas encontrados al integrar tus recursos.

## Código propio en Juego

| Archivo | Responsabilidad |
|---|---|
| [Jugador.h](../../Juego/Jugador.h) | Vida, curación, espera del golpe e inventario. |
| [Inventario.h](../../Juego/Inventario.h) | Cantidades, gasto, posesión de armas y daño. |
| [Enemigo.h](../../Juego/Enemigo.h) / [Enemigo.cpp](../../Juego/Enemigo.cpp) | Estados, clips, persecución, ataque, muerte y señal de carne. |
| [Combate.h](../../Juego/Combate.h) / [Combate.cpp](../../Juego/Combate.cpp) | Comprobar obstáculos entre dos puntos. |
| [Recolectable.h](../../Juego/Recolectable.h) | Recogida y reaparición del objeto fijo de Knuckles. |
| [ManoPrimeraPersona.h](../../Juego/ManoPrimeraPersona.h) / [cpp](../../Juego/ManoPrimeraPersona.cpp) | Dibujo y movimiento de mano, bate y Knuckles sostenidos. |
| [Mapa.h](../../Juego/Mapa.h) | Casa, cueva, escala, hundimiento y posiciones principales. |
| [Estructura.h](../../Juego/Estructura.h) / [cpp](../../Juego/Estructura.cpp) | Cargar casa/cueva con cajas separadas de paredes y pisos. |
| [Clima.h](../../Juego/Clima.h) / [cpp](../../Juego/Clima.cpp) | Ciclo meteorológico y lluvia adaptada de la rama original. |
| [Partida.h](../../Juego/Partida.h) / [cpp](../../Juego/Partida.cpp) | Defensas, cajas, premios, apariciones, ritual, jefe y victoria. |
| [PartidaObjetos.cpp](../../Juego/PartidaObjetos.cpp) | Árboles, carne y comprobaciones de construcción de la misma clase Partida. |

PartidaObjetos.cpp no define una segunda partida: implementa más métodos declarados en Partida.h. Se separó para no concentrar todas las tareas en un solo archivo enorme.

## Archivos de coordinación y entrada

| Archivo | Cambio realizado |
|---|---|
| [Scenario.h](../../Scenario.h) / [Scenario.cpp](../../Scenario.cpp) | Carga tus recursos, coordina las clases, procesa acciones y actualiza la interfaz. |
| [DemoTemplateOGL.cpp](../../DemoTemplateOGL.cpp) | Negan como personaje, colisión de torso, controles FPS, actualización y activación opcional de verificaciones. |
| [InputDevices/KeyboardInput.cpp](../../InputDevices/KeyboardInput.cpp) | A/D laterales, entradas conservadas y retirada del arrastre de ratón anterior. El salto original permanece. |
| `DemoTemplateOGL.vcxproj` y `.filters` | Registran los archivos para compilar y mostrarlos agrupados en Visual Studio. |

## Correcciones dentro de la base

| Archivo | Por qué se tocó |
|---|---|
| [Base/Utilities.cpp](../../Base/Utilities.cpp) | Convertir imágenes de FreeImage a 32 bits antes de leerlas; corrige texturas indexadas que provocaban fallos al cargar. |
| [Base/MeshGL33.cpp](../../Base/MeshGL33.cpp) | Elegir la textura de color y restablecer material por malla; evitar usar normales/metal como color. |
| [Base/Model.h](../../Base/Model.h) / [cpp](../../Base/Model.cpp) | Pausar clips, reiniciar la animación correcta y evitar animadores inválidos al clonar modelos estáticos. |
| [Base/Animation.h](../../Base/Animation.h) / [cpp](../../Base/Animation.cpp) | Consultar el nombre de los clips e inicializar matrices de canales sin pesos. |
| [Base/Scene.h](../../Base/Scene.h) | Evitar resolver movimiento innecesario de objetos fijos y retirar la demostración que borraba objetos al pisarlos. |
| [Terreno.h](../../Terreno.h) | Hacer coincidir la separación de vértices usada por Superficie con la malla dibujada. |
| [Water.h](../../Water.h) | Animar por tiempo transcurrido, no por número de cuadros dibujados. |
| [Texto.cpp](../../Texto.cpp) | Convertir todos los mensajes a mayúsculas en un punto común. |

Las modificaciones del motor resuelven necesidades concretas. Para cambiar daño de un zombi no debes empezar por Utilities o el shader.

## Recursos y preparación

- `models/mojo/*.glb`: recursos que carga el juego. Se prepararon casa, cueva, zombi animado, mano y piezas del dragón; no todos son copias idénticas del archivo descargado.
- `Arte/`: editables preparados de mano, zombi y picos. Los originales de Downloads/POO/Modelos GLB se conservaron.
- `casa_colisiones.txt` y `cueva_colisiones.txt`: cajas que permiten entrar.
- `cercas_construibles.txt` y `cerca_casa_01...07.glb`: secciones que antes estaban preinstaladas y ahora se construyen.
- `skydome/cielo_atardecer.jpg`, `grass1.jpg`, `terreno_estructuras.png` y `agua_plana.png`: entorno y altura.
- `shaders/lluvia.*` y `water.vsgl`: lluvia y ondas.

El shader general es sencillo y no reproduce todos los nodos de Blender ni un material PBR completo. El café de la cueva/rocas se ajustó también en el material que usa la luz ambiental, para evitar que predominara un aspecto gris.

## Pruebas y respaldos

`Pruebas/ValidarPartida.cpp` verifica la partida actual. `ValidarEstructuras.cpp` recorre casa y cueva. Los archivos ValidarCombate/ValidarEquipo corresponden a comprobaciones de etapas previas; sus expectativas históricas no sustituyen la verificación actual.

Los respaldos `respaldo_etapa...` conservan archivos anteriores. No copies una carpeta entera de respaldo sobre el proyecto actual para cambiar solo un daño: podrías deshacer sistemas posteriores.
