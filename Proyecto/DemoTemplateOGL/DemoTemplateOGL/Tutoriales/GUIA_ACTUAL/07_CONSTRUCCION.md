# 07. Construcción, cercas, picos y torretas

[Volver al índice](00_INICIO.md)

## Construcción en puntos preparados

El sistema usa sitios fijos, no un editor libre. Las marcas muestran dónde se puede construir. Al aproximarte y pulsar E, `Partida::interactuar()` busca la construcción pendiente más cercana.

Hay dos defensas de picos al frente, dos torretas y las siete cercas retiradas de la casa. Cada cerca/picos cuesta **5 maderas**; cada torreta cuesta **5 metales**.

Las siete cercas originales ya no están dibujadas dentro del GLB de la casa y se retiraron sus cajas antiguas. Sus versiones individuales se cargan inactivas; aparecen al construir. `models/mojo/cercas_construibles.txt` guarda sus archivos y posiciones locales respecto a la casa.

## Qué contiene Defensa

`modelo` es la geometría que aparecerá, `marca` es el indicador del sitio y `construida` recuerda su estado. `tipo` distingue picos y torreta. La torreta también utiliza un modelo de línea para su trazo rojo.

El procedimiento es:

```text
Encontrar sitio cercano -> comprobar 5 materiales
    -> comprobar espacio -> gastar -> activar modelo -> ocultar marca
```

El orden importa: si el espacio está ocupado, no se cobran materiales.

## Por qué te podías quedar encerrado

Antes se activaba una torreta aunque el personaje ocupara su caja. Ahora `lugarLibre()` comprueba la ocupación antes de permitirla. Si estás encima de la marca, pide que te apartes.

Las cercas tenían otra dificultad: su caja completa incluía aire entre patas diagonales. `ajustarColisionPicos()` estrecha la parte delgada de la barrera. `picosLibres()` revisa que no encierre al jugador, a un zombi o al jefe.

Estos puntos ya fueron diseñados en el mapa; una cerca puede unirse a una pared o a otra sección. No se bloquea esa unión como si fuera un error de colocación libre. Aun así, no se permite construir dentro del personaje.

La comprobación es una aproximación con cajas. No reproduce la superficie de cada astilla o hueco del modelo.

## Daño de picos

`actualizarDefensas()` revisa si hay zombis junto a la barrera. Al contacto hace **35 de daño** y espera **0.8 segundos** antes de volver a hacerlo. La zona considera las dimensiones del modelo; no queda restringida al tamaño de los primeros picos de prueba.

## Ataque de torretas

Una torreta construida busca un zombi visible hasta 28 unidades. Comprueba obstáculos y hace **30 de daño cada 0.65 segundos** cuando encuentra un objetivo. Gira hacia él y muestra un trazo rojo corto.

El disparo actual es instantáneo: no se simula una bala viajando. El trazo es la representación visual. Las paredes bloquean el ataque; las cajas de loot se excluyen de esa comprobación para que la caja producida no inutilice su propia torreta.

La caja se sitúa delante de la orientación de la torreta al generarse. Su reaparición sigue esperando un lugar libre.

## Qué persiste y qué cambia

Las defensas construidas permanecen durante esa partida. No tienen todavía un sistema de vida ni destrucción por zombis; esa fue la simplificación acordada. R limpia la partida, devuelve las marcas y exige reunir materiales otra vez.

Para editar un coste debes revisar la comprobación, el descuento y el texto del aviso en `Partida.cpp`. Cambiar solo «5 maderas» en pantalla no cambia el precio real.
