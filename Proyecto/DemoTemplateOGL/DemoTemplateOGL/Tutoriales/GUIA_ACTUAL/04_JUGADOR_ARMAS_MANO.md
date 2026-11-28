# 04. Jugador, inventario, armas y mano de Negan

[Volver al índice](00_INICIO.md)

## Jugador es la regla; Model es el aspecto

[Juego/Jugador.h](../../Juego/Jugador.h) guarda vida, inventario y espera entre golpes. El modelo de Negan se carga en DemoTemplateOGL.cpp. Así puedes cambiar una regla de daño sin editar el cargador gráfico.

La vida empieza en 100. `recibirDanio()` resta sin bajar de cero. `curar()` suma sin superar 100 y no revive a un jugador muerto. `estaVivo()` responde si queda vida. Al morir se bloquea el movimiento normal y puedes reiniciar con R.

## Inventario

[Juego/Inventario.h](../../Juego/Inventario.h) cuenta recursos y guarda el arma elegida. `agregar()` incorpora unidades; `gastar()` comprueba primero si alcanza y solo entonces descuenta. Por eso intentar construir sin materiales no debería producir un contador negativo.

Las armas se guardan como posesión única. Recoger Knuckles otra vez no genera cantidades infinitas de armas. Equipar comprueba que tengas el objeto. El puño siempre está disponible.

`Recurso::Piedra` permanece como categoría antigua en el enum, pero la roca suelta fue retirada y Piedra no forma parte de los premios actuales. No confundas una opción declarada con una mecánica activa.

| Arma | Daño | Golpes contra un zombi con 100 de vida |
|---|---:|---:|
| Puño | 25 | 4 |
| Bate | 50 | 2 |
| Knuckles | 100 | 1 |

Los golpes se acumulan. Un golpe de bate y dos de puño también suman 100.

## El recorrido de un ataque

1. F o el clic pide `Scenario::intentarGolpe()`.
2. Jugador comprueba que siga vivo y que hayan pasado 0.45 segundos desde el intento anterior.
3. Se guarda el daño del arma y la mano comienza su movimiento.
4. Al cruzar el segundo 0.18, `ManoPrimeraPersona::actualizar()` devuelve true una sola vez.
5. `Scenario::aplicarGolpe()` busca un objetivo cercano, delante del jugador y sin una pared que bloquee el ataque.
6. Según el objetivo, se resta vida a un zombi/jefe o se rompe una caja.

El alcance normal de golpe es 3.2 unidades. Hay un cono frontal: no se golpea todo lo que está alrededor. La comprobación se hace al contacto; empezar el movimiento no garantiza acertar. Tampoco puedes cambiar o recoger un arma durante el golpe.

`danioPendiente` se limpia al procesar el contacto. Eso evita aplicar daño en todos los cuadros de la animación.

## La mano que ves

[Juego/ManoPrimeraPersona.cpp](../../Juego/ManoPrimeraPersona.cpp) carga `models/mojo/mano_negan.glb`. La mano y el antebrazo se extrajeron del Negan original conservando sus texturas y parte de la chaqueta. El editable preparado está en `Arte/ManoNegan/mano_negan.blend`.

La animación actual consiste en mover y girar esa malla completa. No usa huesos de dedos ni una animación completa de Negan. En tercera persona, Negan sigue sin una animación corporal nueva de caminar/pegar.

Una curva `sin()` hace que la mano avance y regrese. El balanceo depende del desplazamiento real del jugador: mantener W contra una pared no debería simular caminar.

Knuckles y el bate son modelos visuales adicionales unidos a la transformación de la mano. Sus posiciones no son las de los objetos del mapa. Estas copias sostenidas no bloquean físicamente al jugador.

## Ajustes que sí puedes localizar

| Qué quieres cambiar | Dónde |
|---|---|
| Vida máxima | `Jugador.h`, `vidaMaxima` |
| Daño de cada arma | `Inventario.h`, `getDanio()` |
| Espera de ataque | `Jugador.h`, `intervaloGolpe` |
| Duración y contacto visual | `ManoPrimeraPersona.h`, `duracionGolpe` y `contacto` |
| Posición de la mano | `ManoPrimeraPersona.cpp`, `getTransformacion()` |
| Tamaño/giro del objeto sostenido | Bloques `Arma::Bate` y `Arma::Knuckles` en `dibujar()` |

Si cambias la duración del golpe, revisa también su tiempo inicial de reposo y la espera del jugador; actualmente los tres están coordinados en 0.45 segundos.
