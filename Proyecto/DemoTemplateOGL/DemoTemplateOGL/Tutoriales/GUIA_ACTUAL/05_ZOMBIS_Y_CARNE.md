# 05. Zombis, estados, apariciones y carne

[Volver al índice](00_INICIO.md)

Lee [Enemigo.h](../../Juego/Enemigo.h) antes de [Enemigo.cpp](../../Juego/Enemigo.cpp). El primero muestra las variables; el segundo contiene las decisiones.

## Los cuatro estados

| Estado | Qué hace |
|---|---|
| Quieto | Espera; mantiene una pose sin avanzar la caminata. |
| Persiguiendo | Propone un movimiento por el terreno y reproduce caminar. |
| Atacando | Espera el contacto, comprueba alcance y termina su ciclo. |
| Muerto | Deja de atacar, reproduce la caída y luego se oculta. |

`cambiarEstado()` selecciona el clip y reinicia el reloj. `actualizar()` pregunta en qué estado está y decide qué corresponde hacer.

| Ajuste | Valor actual |
|---|---:|
| Vida | 100 |
| Velocidad | 4.2 unidades/s |
| Detección | 45 unidades |
| Distancia para detenerse | 2.4 |
| Alcance de daño | 3 |
| Daño | 10 |
| Momento del contacto | 0.65 s dentro del ataque |

`golpeRealizado` recuerda que el ataque ya hizo su comprobación. Si no existiera, cada cuadro posterior al contacto podría restar otros 10 puntos. Alejarse antes del contacto o ponerse detrás de una pared hace que el ataque falle.

## Animaciones

El FBX `ANiM zombis.fbx` traía un maniquí y una sola secuencia. Se dividió en Caminar (cuadros 1–48), Atacar (49–96) y Morir (97–168), y se adaptó el esqueleto al aspecto del zombi anterior.

El juego carga `models/mojo/zombi_animado.glb`; el editable preparado está en `Arte/Zombi/zombi_preparado.blend`. Los pesos indican qué huesos mueven cada vértice. La adaptación es de prototipo y puede necesitar pulido en hombros o dedos.

El cargador utiliza los nombres de clips, no supone que el primero siempre sea caminar. Al cambiar de clip, el motor reinicia el nuevo. La caída se muestra antes de ocultar el cuerpo, pero su colisión desaparece al morir para no bloquear el paso.

## Apariciones

Se cargan seis zombis: dos activos y cuatro de reserva. La primera aparición adicional se intenta a los 20 segundos; después, cada 18. Se reutiliza una instancia muerta que ya terminó su caída.

`Partida::actualizarApariciones()` elige entre puntos fijos del mapa, comprueba distancia al jugador y que el espacio esté libre. No es búsqueda de caminos avanzada: el zombi intenta acercarse en línea hacia Negan y las colisiones frenan los pasos que no puede dar.

## Carne: un evento por muerte

Al llegar a cero vida, `recibirGolpe()` activa `carnePendiente`. `tomarCarnePendiente()` entrega esa señal una vez y la limpia. Esto evita que un cadáver suelte comida continuamente.

[PartidaObjetos.cpp](../../Juego/PartidaObjetos.cpp), en `actualizarCarne()`, usa esa señal para mostrar una pieza cerca del lugar de muerte. Hay un conjunto reutilizable de 12 piezas; se ocultan al recogerlas o tras 60 segundos.

La carne no tiene caja sólida: puedes caminar sobre ella. E recoge la pieza cercana y cura **5**, hasta el máximo de vida. El aviso de carne tiene prioridad sobre construir cuando estás a su alcance.

Reiniciar, retirar una aparición inválida y terminar la partida no deben generar premios artificiales. Por eso existe `cancelarCarne()` y se limpian las señales al reiniciar.

Para estudiar este sistema, sigue solo a un zombi y explica cada transición. Después lee el bucle que recorre la lista de seis; repite la misma regla para cada uno.
