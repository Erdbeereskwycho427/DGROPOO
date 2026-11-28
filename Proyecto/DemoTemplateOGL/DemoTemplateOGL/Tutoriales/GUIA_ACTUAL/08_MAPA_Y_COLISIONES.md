# 08. Mapa, casa, cueva, árboles y agua

[Volver al índice](00_INICIO.md)

## Posiciones principales

[Juego/Mapa.h](../../Juego/Mapa.h) reúne las referencias principales: casa (0,25), cueva (-100,165), escala de cueva 1.6 y hundimiento 0.7. La posición de Knuckles se calcula a partir de la cueva: aproximadamente (-101.6,165).

El altar está en (75,130) y se prepara en `Partida::prepararIsla()`. Las listas de cajas y apariciones están en Partida.cpp; los puntos de árboles están en PartidaObjetos.cpp.

La casa se movió al centro y la cueva hacia el borde norte del mapa, sin acercarla a la isla. Se trasladaron sus rutas de comprobación y se niveló el suelo de sus nuevas zonas.

## Modelo visible frente a caja de colisión

Una malla determina lo que ves. Una caja de colisión determina dónde el juego considera que hay un obstáculo. Son cosas distintas.

La caja general de una casa incluiría su interior vacío. Por eso [Estructura.cpp](../../Juego/Estructura.cpp) elimina esa caja grande y crea varias pequeñas para paredes, pisos y rocas.

`models/mojo/casa_colisiones.txt` y `cueva_colisiones.txt` contienen filas como:

```text
pared centroX centroY centroZ mitadAncho mitadAlto mitadProfundidad
```

Las medidas finales son **medias dimensiones**: una mitad de ancho 2 significa un ancho total de 4. Las posiciones son locales a la estructura. Estructura multiplica centro y tamaño por su escala y después suma su posición en el mapa.

Los pisos tienen `walkeable = true`; las paredes detienen el movimiento. C permite ver las cajas. Al quitar las siete cercas preinstaladas se retiraron también sus colisiones, para que no quedaran paredes invisibles.

## Cueva ampliada y bajada

La malla y sus colisiones se amplían juntas por 1.6. La altura de colocación es la superficie del terreno menos 0.7, para enterrar un poco las bases de las rocas. El suelo transitable sigue siendo el terreno; no se baja al personaje por la misma cantidad.

Cambiar solo la malla sin sus cajas produciría paredes que no coinciden. Cambiar solo el terreno puede crear escalones o dejar una construcción suspendida.

## Terreno

`skydome/terreno_estructuras.png` es un mapa de altura. Sus tonos de gris se convierten en elevación; en esta plantilla el canal de altura se escala por 1/10. `Terreno::Superficie(x,z)` consulta la altura de los triángulos para apoyar al personaje y situar objetos.

El mapa tiene 400 por 400 unidades y su centro está cerca de (0,0). Las zonas de casa, cueva e isla se prepararon con superficies adecuadas y transiciones a su alrededor.

Mover una estructura a otra región requiere **mover el modelo, sus puntos dependientes, nivelar el mapa de altura y revisar la ruta**. Editar una coordenada de Mapa.h no modifica automáticamente el PNG. Por eso mover edificios no es un buen primer ejercicio.

## Árboles

Hay un árbol original y 24 copias adicionales. Comparten la geometría del recurso, con pequeñas variaciones de escala. `prepararArboles()` reduce la caja al tronco: unos 0.6 de ancho total, en vez de bloquear toda la copa. Las hojas son visuales y no impiden caminar bajo su contorno.

## Agua del ritual

Cinco franjas de Water rodean la isla y dejan un acceso de tierra al sur. No es un sistema de natación: el canal es poco profundo y no aplica daño ni ralentización.

Water usa geometría y una textura, mientras el shader añade ondas y movimiento de coordenadas de textura. Su reloj avanza con segundos, para que el agua no vaya más rápido simplemente por tener más FPS.

El agua está 0.35 por debajo de la isla y las ondas son pequeñas. El altar y sus pilares distinguen esta zona como un punto de interacción. El paso seco se verifica con las colisiones reales del jugador.
