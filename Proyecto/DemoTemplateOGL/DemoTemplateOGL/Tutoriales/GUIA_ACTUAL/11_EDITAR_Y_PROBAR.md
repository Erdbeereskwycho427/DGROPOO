# 11. Cómo estudiar, editar y comprobar sin perderte

[Volver al índice](00_INICIO.md)

## Método de trabajo

1. Decide un cambio pequeño y describe qué debe pasar en pantalla.
2. Localiza la clase responsable con el índice de esta guía.
3. Haz una copia del archivo antes de experimentar.
4. Cambia un dato, guarda y compila en Debug/x64.
5. Prueba la acción que debe cambiar y una que deba seguir funcionando.
6. Si algo falla, corrige o deshaz ese cambio antes de acumular otro.

En Visual Studio, Ctrl+Shift+F busca en el proyecto y F12 suele llevar a la definición. Si encuentras una llamada, busca también su implementación. Una declaración en `.h` no siempre contiene la regla.

## Ejercicios en orden

### 1. Cambiar daño

En Enemigo.h cambia temporalmente `danio = 10` por 5. Deja que un ataque acierte: la vida debería pasar de 100 a 95 una sola vez por ciclo. Después restaura el valor. No cambies simultáneamente velocidad, alcance y vida.

### 2. Cambiar velocidad

Edita `velocidad = 4.2f`. Comprueba que el avance cambia, pero el daño y la distancia de detección siguen igual. Recuerda que la multiplicación por segundos hace independiente el avance de los FPS.

### 3. Cambiar arma

En `Inventario::getDanio()` modifica solo el bate, por ejemplo a 25. Un zombi sano necesitaría cuatro golpes de bate. Comprueba que Knuckles siga haciendo 100. El texto de esta guía no modifica las reglas del programa.

### 4. Cambiar un premio

Revisa `Partida::premio()` y `otorgar()`. Para cambiar la cantidad de madera/metal debes editar el rango de cantidad; para quitar un tipo de premio, cambia la lista de opciones. No agregues Knuckles a esa lista si quieres conservar su exclusividad en la cueva.

### 5. Cambiar una caja

Modifica un punto X/Z en `prepararCajas()`. Prueba que aparezca fuera de paredes, que puedas acercarte, romperla y que reaparezca al alejarte después de la espera. Las cajas de torreta tienen un índice de defensa; no alteres esos índices como si fueran simples coordenadas.

### 6. Cambiar una construcción

Revisa coste, texto y descuento juntos. Para los picos también prueba construir encima de la marca: debe rechazarlo sin gastar; después apártate y verifica que se pueda construir y salir.

### 7. Cambiar la mano

En `getTransformacion()` ajusta poco a poco la posición inicial. X mueve lateralmente, Y cambia altura y Z profundidad en la cámara. Prueba puño, bate y Knuckles: un ajuste que favorezca un arma puede sacar otra de pantalla.

## Tabla de localización rápida

| Quieres editar | Busca |
|---|---|
| Sensibilidad del ratón | `mouseActions`, DemoTemplateOGL.cpp |
| Velocidad del jugador | `18.0f` dentro de `checkInput` |
| Salto | `input.Space` en KeyboardInput.cpp y aplicación del salto en checkInput |
| Vida y curación | Jugador.h |
| Ataque y detección de zombi | Enemigo.h / actualizar en Enemigo.cpp |
| Carne | prepararCarne / actualizarCarne / interactuar |
| Armas y daño | Inventario.h |
| Duración/contacto de la mano | ManoPrimeraPersona.h |
| Frecuencia de cajas | Espera al romper en Partida::golpear |
| Apariciones de zombis | actualizarApariciones; primera espera en reiniciar |
| Lluvia | Clima.h y Clima.cpp |
| Casa/cueva | Mapa.h, terreno y colisiones |
| Árboles e hitbox de tronco | prepararArboles en PartidaObjetos.cpp |
| Costes y defensa | interactuar / actualizarDefensas |
| Jefe y victoria | actualizarJefe / golpear / objetivo |
| Mayúsculas | Texto::initTexto |

## Qué conviene no tocar al principio

Las matrices de huesos, pesos de vértices, offsets, shaders y carga de texturas son partes del motor. Primero entiende qué pide tu clase y qué devuelve. No necesitas aprender OpenGL entero para cambiar el coste de una cerca.

No elimines un modelo porque esté oculto: la partida puede conservar un puntero para reactivarlo. No agregues un `new Model` dentro del bucle de cada cuadro para simular una reaparición.

## Si algo falla

- **LNK1104 al abrir DemoTemplateOGL.exe:** revisa si el juego sigue ejecutándose. Ciérralo o detén el depurador antes de compilar.
- **No encuentra un GLB:** comprueba nombre, carpeta y directorio de trabajo. Los recursos usan rutas como `models/mojo/...`.
- **Una entrada está bloqueada:** muestra cajas con C. Busca la caja de la pared; ocultar la malla no equivale a retirar su colisión.
- **El material se ve distinto a Blender:** confirma imagen de color y UV. El motor no reproduce todos los nodos ni todos los mapas PBR.
- **Una cantidad cambió pero el texto dice otra:** revisa tanto la regla como el mensaje. La conversión a mayúsculas no cambia números ni costes.
- **Un modelo está enorme o flotando:** distingue escala, posición y origen de la malla; no intentes corregirlo aumentando una caja al azar.

## Comprobaciones disponibles

Las verificaciones de Partida y Estructuras se activan opcionalmente mediante variables de entorno `MOJO_VALIDAR_PARTIDA` y `MOJO_VALIDAR_ESTRUCTURAS`. No forman parte de los controles de una partida normal.

Prueban daño, premios, reapariciones, construcción, obstáculos, ritual, victoria y recorridos interiores; también producen registros y capturas. No sustituyen la revisión visual ni garantizan todos los casos posibles de juego.

Para estudiar a mano, prueba un circuito: consigue bate en cajas, mata un zombi y recoge su carne, reúne cinco materiales, construye, espera lluvia, consigue huesos, entra a la cueva por Knuckles, completa el altar y derrota al jefe. Después usa R y comprueba que la partida vuelva al inicio.

Tu objetivo de estudio no es repetir todo el código de memoria: es poder seguir una acción desde la entrada hasta su resultado, ubicar su regla y saber comprobar un cambio pequeño.
