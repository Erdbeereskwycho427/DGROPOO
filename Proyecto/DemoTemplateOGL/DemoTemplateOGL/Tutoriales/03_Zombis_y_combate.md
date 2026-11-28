# Paso 3: zombis animados y combate basico

## Para probarlo en un minuto

1. Abre `DemoTemplateOGL.sln` en Visual Studio. Selecciona **Debug / x64** y ejecuta con F5.
2. Los dos zombis aparecen cerca del inicio. Acercate a uno; te seguira.
3. Dejalo acercarse: se detiene, hace su ataque y te quita **10 puntos** si sigues a su alcance cuando sus manos hacen contacto. Tu vida aparece arriba.
4. Alejate antes del contacto para evitar el golpe.
5. Ponte de frente, cerca, y pulsa **F**: un golpe mata a un zombi. Su caida se dibuja y despues desaparece.
6. Suelta F antes de volver a pulsarla. Hay 0.45 segundos entre intentos, incluso si golpeas al aire.
7. **R** reinicia este combate: Negan vuelve al inicio con 100 de vida y reaparecen los dos zombis. Tambien sirve despues de morir.
8. **P** conserva el cambio de vista de la plantilla. **C** muestra las cajas de colision.

F es una accion provisional para probar las reglas. Negan sigue siendo tu personaje y todavia no tiene animacion de ataque. Sus acciones visuales seran otro paso.

## La idea, sin tecnicismos

El juego repite dos cosas muchas veces por segundo: **actualizar** lo que pasa y **dibujar** el resultado.

Cada zombi tiene un estado, es decir, una palabra que dice que esta haciendo:

`Quieto -> Persiguiendo -> Atacando -> Persiguiendo...`

`Cualquier estado vivo -> Muerto`

- Si estas lejos, espera. Dentro de 45 unidades te detecta y camina hacia ti.
- A unas 2.4 unidades deja de avanzar y comienza el ataque.
- Su reloj cuenta segundos. A los 0.65 segundos comprueba si aun estas cerca, a una altura semejante y sin una pared entre ambos.
- Si cumple esas condiciones, resta vida. `golpeRealizado` recuerda que ya hizo contacto: evita restarte diez puntos en cada cuadro.
- Termina la animacion antes de iniciar otro ataque. Por eso existe una pausa natural entre golpes.
- Si recibe tu golpe, pasa a Muerto, pierde su caja de colision y reproduce la caida. Un muerto no sigue ni ataca.

Si tu vida llega a cero, Negan deja de caminar y golpear. R permite volver a probar.

## Archivos que debes estudiar, en este orden

### 1. `Juego/Jugador.h`: vida y espera de Negan

Es una clase pequena con reglas. No vuelve a cargar el modelo: el modelo de Negan sigue en `DemoTemplateOGL.cpp`.

- `vida` es el numero que queda.
- `recibirDanio(10)` resta diez sin permitir vida negativa.
- `estaVivo()` responde si su vida es mayor que cero.
- `intentarGolpe()` permite un golpe si estas vivo y ya termino la espera.
- `actualizar(segundos)` reduce esa espera con el paso del tiempo.
- `reiniciar()` devuelve los valores iniciales.

### 2. `Juego/Enemigo.h`: datos y acciones posibles del zombi

El `.h` declara que existe. Los numeros privados son los ajustes que normalmente querras editar.

| Variable | Valor inicial | Que cambia |
|---|---:|---|
| `velocidad` | 1.8 | Distancia que camina por segundo |
| `radioDeteccion` | 45 | Desde donde empieza a seguirte |
| `distanciaParada` | 2.4 | A que distancia deja de caminar |
| `alcanceAtaque` | 3 | Hasta donde puede hacer contacto |
| `danio` | 10 | Vida que quita cada golpe acertado |
| `momentoDelGolpe` | 0.65 | Segundo del ataque en que revisa el contacto |

`Estado` enumera las cuatro opciones. `estado` guarda la opcion actual. Son datos distintos: uno define las opciones y el otro elige una.

### 3. `Juego/Enemigo.cpp`: como hace esas acciones

El `.cpp` implementa lo declarado en el `.h`.

- El constructor carga el zombi una sola vez, ajusta su altura y carga las tres animaciones por nombre.
- `crearColision()` usa una caja de torso; los brazos no ensanchan la colision de la puerta.
- `actualizar(...)` decide si esperar, caminar o atacar.
- `cambiarEstado(...)` reinicia el reloj y selecciona el movimiento correspondiente.
- `recibirGolpe()` lo mata con un solo golpe.
- `reiniciar()` permite reutilizar el mismo zombi sin volver a cargar todo el archivo.

`Enemigo : public Model` significa que Enemigo hereda lo que Model ya sabia hacer: cargar, dibujar y manejar posicion/colisiones. Agregamos comportamiento sin copiar todo el cargador.

### 4. `Scenario.cpp` y `Scenario.h`: coordinar la partida

`inicializarEnemigos()` crea los dos zombis. Para cambiar sus lugares, edita las dos parejas X/Z de `posiciones`.

`update()` se repite cada cuadro: actualiza la espera de Negan, revisa F/R, actualiza cada zombi y deja que Scene resuelva las colisiones.

`intentarGolpe()` busca el zombi vivo mas cercano dentro de 3.2 unidades, frente a Negan y sin obstaculos. Solo mata a uno. El producto `dot` comprueba si esta enfrente: no necesitas cambiar esa formula para ajustar el juego.

`actualizarTextoVida()` modifica el texto solamente cuando cambia la vida; no reconstruye letras innecesariamente en cada cuadro.

`reiniciarCombate()` restaura vida, posiciones y zombis. No crea una segunda copia de los modelos.

### 5. `Juego/Combate.h` y `.cpp`: comprobar paredes

`hayObstaculoEntre(...)` imagina una linea entre los pechos de los personajes. Si una caja de colision cruza esa linea, bloquea el golpe. Usa las mismas cajas del escenario: incluye las paredes separadas de la casa y las rocas de la cueva.

Los pisos no bloquean esa comprobacion. La proteccion depende de las cajas que ya existen: una parte visual sin colision tampoco bloquea golpes.

## De donde salieron las animaciones

Tu `ANiM zombis.fbx` contiene un maniqui con esqueleto y **una sola secuencia** con tres movimientos unidos. El zombi anterior solo tenia geometria y texturas, sin esqueleto.

Prepare una copia: ajuste la pose de brazos y transferi los pesos del maniqui al zombi. Un peso indica cuanto mueve un hueso a cada vertice. Conserve las dos imagenes de textura del zombi.

Separe la secuencia de 30 cuadros por segundo en tres pistas:

| Nombre | Cuadros del FBX | Uso |
|---|---|---|
| `Caminar` | 1–48 | Se repite mientras persigue |
| `Atacar` | 49–96 | Un ciclo antes de poder golpear otra vez |
| `Morir` | 97–168 | Caida; el enemigo se oculta al terminar |

El juego carga `models/mojo/zombi_animado.glb`, que contiene malla, texturas, esqueleto y las tres acciones. El FBX que agregaste y el GLB original siguen intactos.

En `Arte/Zombi/zombi_preparado.blend` puedes ver la preparacion. Las tres pistas estan en el editor NLA. En `Herramientas/Zombis/preparar_zombi.py` esta el proceso reproducible; necesita Blender y guarda los resultados junto al script. Si lo vuelves a generar, revisa el resultado antes de sustituir el GLB del juego.

Esta adaptacion automatica sirve para el prototipo. No equivale a un rig pulido a mano: los hombros y los dedos pueden necesitar retoques si los miras muy de cerca.

## Pequenos cambios en la plantilla

- `Base/Model.h/.cpp`: agregue pausar animacion y corregi el cambio de clip; antes reiniciaba el clip anterior. Ahora reinicia el nuevo.
- `Base/Animation.h/.cpp`: agregue un getter para consultar el nombre del clip y una matriz identidad para canales sin peso. Evita usar datos sin inicializar.
- `DemoTemplateOGL.cpp`: al morir, bloquea caminar y saltar. Conserva el modelo de Negan.
- `DemoTemplateOGL.vcxproj` y `.filters`: registran los archivos nuevos y los acomodan en Juego/Pruebas en Visual Studio.
- `Pruebas/ValidarCombate.h/.cpp`: comprobacion opcional, separada de la partida. Solo corre si se activa `MOJO_VALIDAR_COMBATE`; no necesitas editarla para jugar.

Hay respaldo de los archivos anteriores en `respaldo_etapa3_combate_20261127`.

## Speedrun para aprender a editar

1. Lee `Jugador.h`: entiende vida, resta y espera.
2. Lee las variables de `Enemigo.h`.
3. En `actualizar()` busca los `if`: cada uno responde una pregunta sencilla.
4. Cambia solo `danio` de 10 a 5. Guarda, compila y comprueba que un contacto quite cinco puntos.
5. Deshaz ese cambio o conserva el ajuste que prefieras.
6. Cambia una posicion inicial en Scenario. Compila y comprueba donde aparece.
7. Repite siempre: **un cambio pequeno -> guardar -> compilar -> probar**.

No se carga el modelo en cada cuadro. Crear/cargar ocurre al iniciar; decidir/mover ocurre en `update`; mostrar ocurre en `Draw`. Esa separacion es lo mas importante para entender este paso.
