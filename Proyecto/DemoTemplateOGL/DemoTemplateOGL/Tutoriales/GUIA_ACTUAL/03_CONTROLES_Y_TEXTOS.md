# 03. Controles, cámara, salto y textos

[Volver al índice](00_INICIO.md)

| Entrada | Acción |
|---|---|
| WASD | Caminar hacia delante, atrás y a los lados |
| Ratón | Mirar y girar |
| Clic izquierdo / F | Atacar; F requiere volver a pulsar, el clic mantenido permite repetir según la espera |
| E | Recoger, construir o colocar un hueso, según lo cercano |
| 1 / 2 / 3 | Puño / bate / Knuckles si se posee |
| Espacio | Salto original de la plantilla |
| P | Cambiar entre primera y tercera persona |
| Esc | Liberar o volver a capturar el ratón |
| R | Reiniciar la partida |
| C | Mostrar/ocultar cajas de colisión para revisar |

## De la tecla al movimiento

[InputDevices/KeyboardInput.cpp](../../InputDevices/KeyboardInput.cpp) convierte las teclas en un `GameActions`. `checkInput()` en [DemoTemplateOGL.cpp](../../DemoTemplateOGL.cpp) utiliza esas acciones para proponer una posición.

El avance combina dirección frontal y lateral. Se normaliza para que caminar en diagonal no sea más rápido. La velocidad de teclado es 18 unidades por segundo.

A y D se comprobaron respecto a la pantalla: A mueve a la izquierda y D a la derecha. No deduzcas su dirección mirando solamente el signo de X; la cámara puede estar girada.

`mouseActions()` utiliza el desplazamiento del ratón respecto al centro de la ventana, gira al personaje y cambia la inclinación de la cámara. La sensibilidad está en los factores `.12f`. El código se adaptó de `feature/fpsMouseMove` de la plantilla, conservando el combate propio.

## El salto sí venía incluido

El código previo a nuestros cambios de controles ya contenía:

```cpp
if (KEYS[input.Space] && *actions->jump == 0) {
    *actions->jump = 20;
}
```

También aparece en la rama original de controles FPS. Por eso se conservó. `checkInput()` aplica el desplazamiento de salto y el motor conserva su gravedad y contacto con el suelo. No es una mecánica agregada para esta última revisión.

## Una particularidad de esta cámara

El nombre de `getFirstPerson()` resulta confuso: en esta plantilla, **false corresponde a la vista en primera persona** y true a la vista exterior que seguimos utilizando. Esto está contemplado tanto al ocultar el cuerpo de Negan como al mostrar la mano. Si inviertes solo una de esas comprobaciones, podrías ver el cuerpo delante de la cámara o una mano flotando en tercera persona.

## Todos los textos en mayúsculas

[Texto.cpp](../../Texto.cpp), función `Texto::initTexto()`, convierte su contenido con `std::towupper` antes de construir las letras. Ahí pasan tanto el texto inicial como sus actualizaciones. De esa forma VIDA, MADERA, avisos, ritual y victoria comparten la misma regla.

Esto cambia lo que se muestra en pantalla. No convierte nombres de variables, archivos ni clases a mayúsculas. C++ distingue `vida` de `VIDA`; no renombres todo el código para cambiar el aspecto del texto.

El dibujo de texto usa un atlas: una imagen con caracteres y datos para localizar cada letra. Las mayúsculas evitan el aspecto irregular que se veía con algunas minúsculas. No se sustituyó el sistema por un motor completo de tipografía. Para mensajes del juego, los textos ASCII sin acentos son los más compatibles con este cargador; esta guía sí puede usar español normal.

Scenario conserva el último texto mostrado. Si la vida o el objetivo no cambian, evita reconstruir las letras innecesariamente en cada cuadro.
