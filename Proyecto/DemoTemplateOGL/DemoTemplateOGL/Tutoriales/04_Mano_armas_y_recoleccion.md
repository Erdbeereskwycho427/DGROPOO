# Paso 4: mano, armas y recoleccion

## Prueba rapida

1. Abre la solucion en Visual Studio, selecciona **Debug / x64** y ejecuta con F5.
2. En primera persona ves un brazo de bloques; Negan sigue siendo tu personaje en tercera persona. **P** cambia de vista.
3. Camina hacia delante desde el inicio. El **bate esta cerca de X=3, Z=1** y **Knuckles en X=7, Z=2**.
4. Acercate y orienta al personaje hacia el objeto. Cuando salga **E: recoger**, pulsa E. Desaparece del suelo y el arma se equipa.
5. Usa **1: puno**, **2: bate**, **3: Knuckles**. Solo puedes equipar armas recogidas.
6. **F** inicia el golpe. El dano llega al contacto de la animacion, no al pulsar la tecla. Suelta F antes del siguiente golpe.
7. **R** reinicia la prueba: vida, zombis, inventario y objetos recogibles.

Knuckles es el personaje rojo de tu archivo, usado como arma comica, como pediste. No son las manoplas metalicas del otro archivo.

| Equipo | Dano | Golpes para matar a un zombi sano |
|---|---:|---:|
| Puno | 25 | 4 |
| Bate | 50 | 2 |
| Knuckles | 100 | 1 |

El zombi tiene 100 de vida. Si mezclas armas, los danos se suman: por ejemplo, bate + dos punos tambien lo matan.

## Que se puede recoger

Hay seis clases de objetos del escenario y las seis piezas del dragon:

| Objeto | Resultado | Lugar aproximado X/Z |
|---|---|---|
| Tronco | Una madera | 0 / 7 |
| Roca suelta | Una piedra | 10 / 10 |
| Lingote | Un metal | 9 / 6 |
| Comida | Una comida | 3 / 10 |
| Bate | Obtienes y equipas el bate | 3 / 1 |
| Knuckles | Obtienes y equipas Knuckles | 7 / 2 |
| Cada pieza del dragon | Un hueso, hasta seis | Grupo del esqueleto cerca de -43 / 145 |

La casa, la cueva y el dragon completo no se recogen. La caja de recursos y los arboles siguen como modelos del escenario; todavia no tienen saqueo o tala. Recoger comida la guarda: aun no la consume ni cura. Reunir huesos los cuenta: la invocacion del jefe es un paso posterior.

## Como funciona, en palabras sencillas

**La mano:** son cuatro cubos: manga, antebrazo, puno y pulgar. No necesita huesos ni animaciones importadas. C++ cambia su posicion y giro durante 0.45 segundos. Una curva de seno hace que avance y regrese suavemente. Al caminar hay un balanceo pequeno que depende del movimiento real; no se balancea por mantener W contra una pared.

La mano se dibuja al final del mundo 3D, desde la camara, y antes de los textos. Por eso queda en la esquina de la pantalla aunque gires o mires arriba. Usa su propia proyeccion y no mueve la camara del escenario. En tercera persona esta capa no se dibuja y se conserva el cuerpo de Negan.

**El golpe:** F pide iniciar una animacion. Se guarda el dano del arma actual. Al llegar al segundo 0.18, la mano avisa una sola vez que hubo contacto; Scenario busca un zombi cercano y enfrente, comprueba paredes y resta ese dano. Si ya te alejaste, falla. No permite cambiar o recoger armas durante el golpe.

**Recoger:** cada Recolectable apunta a un modelo que ya existe. E busca el mas cercano, delante del personaje y sin una pared entre ambos. Suma una unidad al inventario y desactiva el modelo del suelo. Desactivarlo tambien quita su colision. No lo borramos, porque Scene aun tiene su direccion guardada y R lo debe restaurar.

El alcance de recogida se calcula desde la caja del objeto, no solo desde su origen. Esto ayuda con piezas grandes del dragon que comparten un origen y estan alejadas de el. Las cajas son aproximaciones; no estamos haciendo una seleccion exacta por cada triangulo.

## Que archivo hace cada cosa

### `Juego/Inventario.h`

Guarda cantidades y el arma equipada. Tiene las reglas de dano en `getDanio()`. Edita **25 / 50 / 100** para cambiar la fuerza de cada arma. `equipar()` revisa que hayas recogido el arma; `agregar()` suma una unidad y equipa las armas nuevas.

`enum class` es una lista de opciones con nombre. `Arma::Bate` se entiende mejor que escribir un numero suelto, como 1, por todo el programa.

### `Juego/Recolectable.h`

Relaciona un modelo con un tipo de recurso y un nombre. `recoger()` suma y oculta; `reiniciar()` vuelve a mostrarlo. No carga una segunda copia del modelo del mundo.

### `Juego/ManoPrimeraPersona.h` y `.cpp`

Construye y dibuja los cuatro cubos. Carga copias visuales de Knuckles y el bate para sostenerlas en la mano; estas copias no tienen colisiones en el mundo ni se agregan a `ourModel`.

Ajustes utiles:

- `duracionGolpe = 0.45f`: duracion completa. Si la cambias, ajusta tambien el intervalo de `Jugador.h` y el tiempo inicial de reposo de la mano.
- `contacto = 0.18f`: segundo en que aplica dano. Debe quedar dentro de la duracion.
- `lugar(.34f, -.31f, -.88f)` en `getTransformacion()`: posicion de reposo. X positiva mueve a la derecha; Y negativa baja; Z mas negativa aleja.
- Los cuatro `agregarCubo(...)`: centros, medias dimensiones y colores del brazo.
- Los bloques `Arma::Knuckles` y `Arma::Bate` dentro de `dibujar()`: posicion, escala y giro de cada objeto sostenido.

No necesitas abrir Blender para cambiar esta animacion. Los modelos originales de las armas siguen intactos.

### `Juego/Jugador.h`

Ahora contiene el inventario, ademas de vida y espera entre golpes. `reiniciar()` limpia las cantidades y vuelve al puno.

### `Juego/Enemigo.h` y `.cpp`

Agregue `vida = 100`. `recibirGolpe(danioRecibido)` resta la cantidad y solo inicia la muerte al llegar a cero. Si sigue vivo, conserva su comportamiento de perseguir y atacar.

### `Scenario.h` y `.cpp`

Coordinan las clases:

1. `inicializarRecoleccion()` relaciona los nombres de modelos con recursos y coloca los objetos de prueba.
2. `buscarRecogible()` encuentra un candidato valido.
3. `recogerCercano()` intenta recogerlo.
4. `equiparArma()` cambia el equipo si esta disponible y no hay un golpe en curso.
5. `intentarGolpe()` empieza la animacion.
6. `aplicarGolpe()` comprueba alcance y resta vida al contacto.
7. `actualizarTextoInventario()` muestra cantidades, arma y la ayuda E cuando corresponde. Solo cambia las letras si el texto es distinto.

`update()` sigue siendo el ciclo que se repite cada cuadro. `Render()` dibuja el mundo, la mano en primera persona y despues los textos.

### Otros archivos modificados

- `Juego/Combate.h/.cpp`: agregue la comprobacion entre dos puntos para que la recogida respete paredes. El combate conserva la misma comprobacion de obstaculos.
- `DemoTemplateOGL.vcxproj` y `.filters`: registran las clases nuevas en Visual Studio.
- `Pruebas/ValidarEquipo.h/.cpp`: comprobacion opcional de dano, inventario, animacion y capturas del render. No corre en una partida normal.
- `Pruebas/ValidarCombate.cpp`: adapta sus pruebas anteriores al dano por arma y al contacto retrasado.
- `DemoTemplateOGL.cpp`: activa las pruebas solo si existe la variable de entorno correspondiente. No cambia el modelo de Negan.

## Para agregar otro objeto recogible: pasos que se repiten

1. Carga su modelo en la lista habitual de `cargarModelosMojo()`.
2. Busca el nombre que tendra en `modelo->name`.
3. Agrega ese nombre a la lista de `inicializarRecoleccion()`, con el tipo de recurso y el texto que quieras mostrar.
4. Decide su posicion. Si es un tipo nuevo, agregalo tambien a `Recurso`, al inventario y al texto de cantidades.
5. Guarda, compila y prueba E una sola vez. Debe desaparecer y aumentar una sola unidad.
6. Prueba R: debe reaparecer y el contador volver a cero.

Estudia primero Inventario, despues Recolectable y luego los metodos de Scenario. Deja las matrices y el dibujo para el final; puedes ajustar el juego sin memorizar esas formulas.

Respaldo previo a esta etapa: `respaldo_etapa4_mano_20261128`.


## Comprobaciones realizadas

Compilacion Debug/x64 correcta. Pasaron 37 verificaciones de mano, armas y recogida,
incluida la recogida real de todos los recursos y los seis huesos. Tambien pasaron
las 19 pruebas previas de combate y animacion, actualizadas al contacto retrasado.
La casa y la cueva conservaron sus recorridos: 141 posiciones y 21 paredes detectadas.
El arranque bajo depuracion termino sin infracciones de acceso ni excepciones sin controlar.
Se observaron 97–137 FPS con dos zombis en esta prueba; no es una garantia para cualquier equipo.
El brazo agrega solo 48 triangulos. Las armas usan sus modelos existentes y se cargan una sola vez.
