# Mojo Dojo Casa Haus: guía del proyecto actual

Esta guía explica el juego tal como quedó el 28 de noviembre de 2026. Empieza aquí: los tutoriales 03 y 04 que están fuera de esta carpeta describen etapas anteriores y contienen valores o comportamientos que después cambiamos.

## Qué estás programando

Es un juego en C++ que utiliza una plantilla de OpenGL. Blender sirve para preparar modelos; el programa C++ carga esos archivos, dibuja la escena y aplica las reglas de la partida. No estás trabajando dentro de Unity ni Unreal.

El ciclo jugable es: romper cajas, conseguir materiales y armas, construir defensas, buscar huesos durante la lluvia, llevarlos al altar y derrotar al dragón. Knuckles se recoge dentro de la cueva. Los zombis dejan carne que cura.

## Por dónde empezar

Abre la solución `DemoTemplateOGL.sln`, selecciona **Debug / x64** y usa F5. La solución está una carpeta por encima de los archivos `Scenario.cpp` y `DemoTemplateOGL.cpp`.

No necesitas activar ninguna variable de pruebas para jugar. Si ya tienes el juego abierto y quieres recompilar, ciérralo o detén la depuración con Shift+F5.

Lee los capítulos en este orden. No intentes memorizar todos los archivos de golpe.

| Parte | Qué vas a entender |
|---|---|
| [01. Conceptos de C++](01_CONCEPTOS_CPP.md) | Clases, variables, funciones, punteros y vectores usados aquí. |
| [02. Arranque y ciclo del juego](02_CICLO_Y_CARPETAS.md) | Qué sucede desde F5 hasta cada cuadro de pantalla. |
| [03. Controles, cámara y textos](03_CONTROLES_Y_TEXTOS.md) | WASD, ratón, salto y letras en mayúsculas. |
| [04. Jugador, armas y mano](04_JUGADOR_ARMAS_MANO.md) | Vida, inventario, daño y animación de la mano de Negan. |
| [05. Zombis y carne](05_ZOMBIS_Y_CARNE.md) | Estados, ataques, animaciones, apariciones y curación. |
| [06. Cajas y premios](06_LOOT_Y_RECOLECCION.md) | Aleatoriedad, materiales, armas y reapariciones. |
| [07. Construcción y defensas](07_CONSTRUCCION.md) | Costes, marcas, picos, torretas y sus colisiones. |
| [08. Mapa y estructuras](08_MAPA_Y_COLISIONES.md) | Casa, cueva, árboles, terreno, agua y cajas de colisión. |
| [09. Lluvia, ritual y jefe](09_LLUVIA_RITUAL_FINAL.md) | Cómo se conecta el objetivo con el final del juego. |
| [10. Qué se modificó](10_ARCHIVOS_MODIFICADOS.md) | Diferencia entre la plantilla y nuestro código. |
| [11. Cómo editar y comprobar](11_EDITAR_Y_PROBAR.md) | Ejercicios concretos y qué revisar cuando algo falla. |
| [12. Revisión de la rúbrica](12_REVISION_RUBRICA.md) | Qué está implementado y qué falta reforzar para la entrega. |

Para una primera lectura, estudia 01–07. Después lee mapa y final. Deja los detalles del motor para cuando puedas explicar el recorrido de una acción, por ejemplo: «pulso F, avanza la mano, llega el contacto y se resta vida».

## Cómo está ordenado

```text
DemoTemplateOGL/                    <- carpeta de la solución
  DemoTemplateOGL.sln
  DemoTemplateOGL/                  <- código y recursos del juego
    DemoTemplateOGL.cpp             <- arranque y controles generales
    Scenario.h / Scenario.cpp       <- escenario y coordinación
    Juego/                         <- reglas propias del videojuego
    Base/                          <- cargador, dibujo, cámara, animaciones
    InputDevices/                  <- lectura de controles
    models/mojo/                   <- GLB usados al ejecutar
    skydome/                       <- cielo y mapas de altura
    shaders/                       <- programas gráficos de la GPU
    Arte/                          <- archivos editables de Blender preparados
    Pruebas/                       <- verificaciones opcionales
    Tutoriales/GUIA_ACTUAL/         <- esta guía
    respaldo_etapa.../             <- versiones anteriores; no son el juego activo
```

Hay una sola solución de nuestro juego. Las dos carpetas anidadas llamadas `FullDemoTemplateOGL-master` son parte de la ubicación de la descarga. Las soluciones de FreeType pertenecen a una biblioteca, no a otro videojuego.

## Valores actuales para orientarte

| Sistema | Valor |
|---|---|
| Vida de Negan / zombi normal | 100 / 100 |
| Puño / bate / Knuckles | 25 / 50 / 100 de daño |
| Ataque de zombi / carne | -10 / +5 de vida |
| Velocidad de zombi | 4.2 unidades por segundo |
| Picos / torreta | 5 maderas / 5 metales |
| Cajas en el mapa / de torreta | 16 / hasta 2, una por torreta |
| Reaparición de cajas | 12 s en el mapa; 18 s en torretas tras romperlas |
| Tiempo seco / lluvia | 60 s / 45 s |
| Casa / cueva / altar | (0,25) / (-100,165) / (75,130), coordenadas X/Z |
| Zombis vivos | Empieza con 2; máximo 6 |

Las distancias son unidades del motor; no debes asumir que un número equivale exactamente a un metro.
