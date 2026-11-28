# Documentación actual

La explicación del juego vigente está en [Tutoriales/GUIA_ACTUAL/00_INICIO.md](Tutoriales/GUIA_ACTUAL/00_INICIO.md).
Incluye el flujo del programa, controles, clases, sistemas, archivos modificados y ejercicios para aprender a editar.

---

Lo que sigue es historial de etapas anteriores. Sus valores y mecánicas pueden haber cambiado.

# Modelos de Mojo dojo casa haus

Se cargan 20 modelos estaticos de escenario, dos zombis de la clase Enemigo y Negan como personaje controlable.
Se cargan seis piezas independientes y una version completa del mismo archivo Blender (LOD4, 2,348 triangulos).

Los originales GLB/BLEND no se modificaron. models/mojo contiene copias estaticas
con transformaciones aplicadas, escala de exposicion y origen colocado en la base.
Para animaciones futuras se deben reutilizar los archivos originales con su rig.

## Distribucion

Los objetos generales conservan la cuadricula. Las seis piezas del dragon forman un grupo en X=-43, Z=145; el jefe completo esta en X=-8, Z=145.
Se conservan el personaje principal y el agua. El cielo utiliza cielo_atardecer.jpg y el suelo grass1.jpg.
Los objetos de demostracion se retiraron de InitGraph para despejar la exposicion.

| N | Modelo | X | Z | Triangulos | Imagenes | Textura maxima |
|---|---|---:|---:|---:|---:|---:|
| 1 | Lingote de plata (999.9_pure_silver_bar.glb) | -54 | 30 | 1,196 | 0 | 0 |
| 2 | Arbol (arbol_low_poly_mi_primer_blender.glb) | -18 | 30 | 437 | 1 | 256 |
| 3 | Manoplas (knuckle_dusters.glb) | -54 | 58 | 14,416 | 6 | 2048 |
| 4 | Knuckles (knuckles.glb) | -18 | 58 | 2,020 | 2 | 1024 |
| 5 | Poste de luz (lamppost_-_poste_de_luz.glb) | 18 | 58 | 14,616 | 18 | 1024 |
| 6 | Comida (low-poly_tbone_steak.glb) | 54 | 58 | 644 | 1 | 512 |
| 7 | Bate (nail_bat_--_nailed_nightmare.glb) | -54 | 86 | 7,476 | 3 | 2048 |
| 8 | Torreta (portal_turret.glb) | -18 | 86 | 9,345 | 4 | 4096 |
| 9 | Caja de recursos (question_block_mario_bros.glb) | 18 | 86 | 820 | 1 | 256 |
| 10 | Tronco (tronco.glb) | 54 | 86 | 28 | 1 | 1024 |
| 11 | Zombi (dos enemigos; posiciones -9,18 y 18,26) | -9 | 18 | 42,506 | 2 | 2048 |
| 12 | Cueva (cueva.glb) | 18 | 114 | 720 | 0 | 0 |
| 13 | Roca (roca.glb) | 54 | 114 | 36 | 0 | 0 |
| 14 | Dragon: parte 1 (dragon_parte_01.glb) | -43 | 145 | 1,625 | 0 | 0 |
| 15 | Dragon: parte 2 (dragon_parte_02.glb) | -43 | 145 | 767 | 0 | 0 |
| 16 | Dragon: parte 3 (dragon_parte_03.glb) | -43 | 145 | 1,368 | 0 | 0 |
| 17 | Dragon: parte 4 (dragon_parte_04.glb) | -43 | 145 | 940 | 0 | 0 |
| 18 | Dragon: parte 5 (dragon_parte_05.glb) | -43 | 145 | 2,673 | 0 | 0 |
| 19 | Dragon: parte 6 (dragon_parte_06.glb) | -43 | 145 | 950 | 0 | 0 |
| 20 | Casa Dojo Haus (dojohaus.glb) | 18 | 170 | 17,139 | 11 | 2048 |
| 21 | Dragon completo - jefe final (dragon_boss.glb) | -8 | 145 | 2,348 | 0 | 0 |

## Observaciones

- Zombi: 42,506 triangulos por enemigo. Reducir o crear niveles de detalle antes de poblar hordas.
- Torreta: cuatro imagenes de hasta 4096 px. El peso de texturas es un candidato claro a optimizar.
- Manoplas: 14,416 triangulos y seis imagenes de hasta 2048 px para un objeto pequeno.
- Poste: 14,616 triangulos y 18 imagenes. Vigilar si se repite muchas veces.
- Superviviente: 17,572 triangulos y 17 imagenes; comparar con el coste de todos los enemigos.
- Cueva (720) y roca (36): geometria ligera.
- Las seis partes del dragon suman 8,323 triangulos; no se incluyen LOD completos superpuestos.
- Lingote, cueva, roca y partes del dragon utilizan materiales sin imagenes de textura.
- Los GLB no contienen clips de animacion. Las copias preparadas son estaticas.
- El shader muestra color e iluminacion sencilla; no reproduce metal/roughness/normal/emision PBR.

## Que se repite al agregar un modelo

En Scenario::cargarModelosMojo, cada fila de recursos se procesa con el mismo ciclo:
cargar archivo -> escala -> posicion sobre terreno -> rotacion -> ourModel.
La separacion y el numero de columnas estan junto al arreglo de recursos.
Los GLB preparados ya estan normalizados; por eso la escala del codigo empieza en 1.

## Casa

Para esta entrega: armarla en Blender y exportarla colocada. Conservar las paredes
individuales para la construccion modular futura. En la captura, empezar con GLB 1k.
Comprobar materiales, aplicar transformaciones, origen en la base y exportar solo la casa.
La casa se exporto desde DOJOHAUS.blend sin modificar el original: 44 piezas, 17,579 triangulos y texturas incrustadas.
Aparece en la fila 6, columna 3 (X=18, Z=170), junto a las ultimas partes del dragon.
La casa usa colisiones por paredes, pilares y pisos. Se abrio un paso de 4 unidades y se amplio la copia un 50 %.

## Respaldo

respaldo_mojo_20261024 contiene los archivos de codigo anteriores y el ejecutable previo.
Para ejecutar desde Visual Studio: Debug / x64; directorio de trabajo = $(ProjectDir).
mojo_carga.log registra cada modelo sin abrir ventanas de aviso; se retiro el titulo y contador de la pantalla.

## Cambios de ambiente

Cielo: skydome/cielo_atardecer.jpg. Textura de suelo: skydome/grass1.jpg.
El relieve usa skydome/terreno_estructuras.png: copia del mapa original con zonas niveladas para casa y cueva.
No hace falta descargar una textura para este cambio: tambien existen texterr.jpg y grass.png.

La pelota azul que seguia al personaje se retiro de ambas vistas: ya no se crea ni se agrega a la lista de modelos.

## Personaje controlable: Negan

DemoTemplateOGL.cpp carga models/mojo/twd_negan.glb como modelo principal.
Se ajusta su altura a 4.5 unidades y la camara a 4.05 unidades desde los pies.
En primera persona se omite el dibujo del jugador para evitar ver el interior de la cabeza.
En tercera persona se dibuja Negan. P alterna las vistas; los controles conservan su mapeo.
El modelo no incluye animaciones de caminar ni atacar; se mueve conservando su pose.

## Limpieza de la escena y color de las rocas

Se retiraron las copias de exposicion de Negan, cercas y puente de metal.
El Negan controlable y la casa siguen cargados; sus archivos de recursos siguen disponibles.
Las posiciones de los otros modelos se conservan mediante el campo casilla.
El color cafe si estaba guardado en los GLB de cueva y roca. Se aplica a las componentes
ambiental y difusa, y se reduce el brillo blanco para que no se vean grises.
No fue necesario reemplazarlo con la textura anterior del piso.

## Piezas del dragon y referencia del jefe

Las seis piezas conservan las proporciones y posiciones relativas del archivo Blender.
Se prepararon con una sola escala y un origen comun: al cargarlas en el mismo punto
se ve la forma del dragon, pero cada pieza sigue siendo un objeto independiente.
El modelo completo usa solamente model_LOD4__0 del mismo Esquelidragons.blend.
Se retiraron de pantalla el nombre del juego, el contador de modelos y el aviso de P.
El registro de carga permanece en mojo_carga.log; FPS y coordenadas conservan su funcionamiento.
La recoleccion de huesos, la transformacion y el combate del jefe aun no se implementan.

## Etapa 1 enemigos que siguen a Negan

Este paso agrega dos zombis que detectan a Negan, lo siguen por el terreno y se
detienen cerca. Aun no hacen dano, no hay vida del jugador ni ataque del jugador.
La ruta es una linea recta hacia Negan: usan las colisiones existentes, pero todavia
no saben encontrar un camino alrededor de una pared. Esta es la primera base del juego.

### Archivos del comportamiento

Juego/Enemigo.h declara la clase Enemigo. Hereda de Model para reutilizar carga,
dibujo y colisiones. Sus datos privados son velocidad, radioDeteccion,
distanciaParada y estado. Un estado puede ser Quieto, Persiguiendo o Cerca.

Juego/Enemigo.cpp contiene el comportamiento. El constructor carga el zombi,
ajusta su altura a 4.5 unidades y lo coloca en el mapa. seguirJugador hace esto:
1. Resta la posicion del zombi a la posicion de Negan para obtener una direccion.
2. Ignora Y para seguirlo horizontalmente. Consulta al terreno para obtener la altura.
3. Si Negan esta a mas de 45 unidades, espera. Si esta a 4 o menos, se detiene.
4. En otro caso, propone avanzar direccion * velocidad * segundos y mira hacia Negan.
5. Scene::update comprueba las colisiones y confirma o rechaza ese movimiento.

Scenario.h guarda una lista de referencias a los enemigos y declara update().
Scenario.cpp crea los dos zombis una sola vez en inicializarEnemigos(). En cada
cuadro, update() llama a seguirJugador y despues a la actualizacion de la plantilla.
ourModel sigue siendo la lista que dibuja y elimina los modelos. enemigos solo sirve
para encontrar a los zombis; no se borran dos veces. Se retiro el zombi estatico de exposicion.

DemoTemplateOGL.cpp conserva a Negan. Marca al jugador como no caminable para
evitar que los zombis lo usen como plataforma. Tambien registra un dato de FPS por segundo en rendimiento_enemigos.log,
sin agregar mensajes a la interfaz. El registro se reinicia al abrir el juego.

DemoTemplateOGL.vcxproj y .filters registran Juego/Enemigo.h y .cpp para compilarlos
y mostrarlos ordenados en Visual Studio. No contienen reglas de jugabilidad.

### Como probar y que numeros puedes cambiar

Abre DemoTemplateOGL.sln, selecciona Debug/x64 y ejecuta con F5.
Al empezar aparecen zombis en (-9,18) y (18,26), cerca de Negan.
Acercate o espera: te siguen. Retrocede o cambia de direccion: se orientan hacia ti.
Si te alejas mas de 45 unidades, dejan de seguirte. P alterna las vistas.
Se detienen antes de entrar en el jugador. Un obstaculo puede detenerlos.

En Enemigo.h, velocidad=1.8 significa 1.8 unidades por segundo, radioDeteccion=45
y distanciaParada=4. En Scenario::inicializarEnemigos se cambian las posiciones iniciales.
Al agregar otra posicion, tambien debes ajustar el limite del ciclo que crea los zombis.

El zombi original tiene 42,506 triangulos. Dos copias suman 85,012; sus texturas
y geometria se conservan mientras las pruebas no indiquen necesidad de reducirlas.
Negan no incluye clips de animacion. Los ejemplos de baile de la plantilla pertenecen
a otros modelos y no constituyen una animacion compatible lista para Negan.
Por ahora ambos personajes se desplazan conservando su pose; no hay animacion de huesos nueva.

enemigos.log registra creacion y cambios de estado; mojo_carga.log registra los objetos
estaticos. El respaldo anterior a esta etapa esta en respaldo_etapa1_enemigos_20261127.
El siguiente paso sera agregar vida y ataques, usando esta clase como punto de partida.

### Comprobacion de esta etapa 27 de noviembre de 2026

Compilacion Debug/x64 correcta. Las pruebas de comportamiento comprobaron deteccion,
distancia cero, pausa, parada sin rebasar, avance por tiempo, altura del suelo y perdida
del objetivo. En la ejecucion real se cargaron los dos zombis, ambos iniciaron la
persecucion y uno llego a la distancia de parada. La mediana de 17 muestras
de rendimiento fue 150 FPS bajo depuracion. Se conserva el modelo original de
42,506 triangulos: esta prueba con dos zombis no justifica reducirlo.
El arranque no produjo fallos de acceso a memoria ni excepciones sin manejar.

## Etapa 2 entrar en la casa y la cueva

La casa se amplio un 50 % y la cueva un 40 % en las copias que usa el juego.
Los archivos Blender originales no se modificaron. La casa conserva sus materiales;
la cueva conserva el cafe corregido en la etapa anterior. Se abrio el paso central
del porton delantero de la casa en su copia de juego, conservando los pilares.

### Tutorial de las colisiones

1. Distinguir dibujo y colision. El modelo visible puede tener un hueco, pero una
   caja general alrededor de toda la construccion rellena tambien ese hueco.
2. Quitar esa caja general. Juego/Estructura.cpp la elimina en el constructor,
   dejando el dibujo de la casa o de la cueva intacto como objeto visible.
3. Crear cajas solo donde hay obstaculos. La casa utiliza 48 cajas y la cueva 20.
   Las paredes bloquean el movimiento; los pisos permiten apoyarse. La puerta queda libre.
4. Ajustar el cuerpo del jugador. Negan tiene brazos extendidos en su pose, pero
   su colision debe parecerse al torso: 1.2 de ancho, 4.5 de alto y 0.9 de fondo.
5. Apoyar la construccion sobre suelo plano. Se preparo un mapa de alturas con
   dos zonas niveladas; el piso de la casa se coloca al ras del terreno.
6. Comprobar movimiento real: entrar, recorrer el interior, salir y chocar contra
   una pared. Poder atravesar todo no seria una colision correcta.

### Archivos y responsabilidades

Juego/Estructura.h declara una estructura que hereda de Model. Estructura.cpp
carga el dibujo, quita la caja gigante y lee las cajas pequenas. Dentro del .cpp,
CajaEstructura reutiliza CollitionBox: una pared es no caminable y un piso caminable.
Las cajas no se dibujan normalmente. C alterna sus contornos de depuracion.

models/mojo/casa_colisiones.txt y cueva_colisiones.txt contienen una caja por linea:
tipo centroX centroY centroZ mitadAncho mitadAlto mitadFondo.
Ejemplo conceptual: pared 0 2 0 3 2 0.2 significa una pared centrada en (0,2,0),
de 6 unidades de ancho, 4 de alto y 0.4 de fondo. Las medidas son locales al edificio.
El programa suma la posicion del edificio para colocarlas en el mundo.

Scenario.cpp usa Estructura para la casa y la cueva y agrega sus cajas a ourModel.
Los otros objetos conservan sus clases y posiciones. DemoTemplateOGL.cpp ajusta
la colision del torso y oculta las cajas al iniciar. Terreno.h corrige el calculo
de separacion entre vertices para que Superficie coincida con el suelo dibujado.
Base/Scene.h omite calculos de movimiento para objetos fijos y retira el ejemplo
que borraba un objeto al pisarlo; ese comportamiento eliminaba pisos transitables.

Pruebas/ValidarEstructuras.h y .cpp estan separados de la jugabilidad. Comprueban
rutas reales con el jugador y conservacion de pisos al activar MOJO_VALIDAR_ESTRUCTURAS.
Los archivos .vcxproj y .filters registran las clases nuevas para Visual Studio.

### Como recorrer las entradas

Ejecutar Debug/x64 con F5. Usar P para primera persona al revisar interiores.
Casa: centro X=18, Z=170. Entrada del porton cerca de X=10.25, Z=172.5;
se accede desde el lado de menor Z y se avanza hacia el patio y la habitacion.
Cueva: centro X=18, Z=114. La abertura esta por el lado de menor X,
aproximadamente X=7, Z=114; el interior transitable esta cerca de X=16, Z=114.
Las colisiones de las rocas son aproximaciones con cajas, no una superficie exacta.
El respaldo de esta etapa esta en respaldo_etapa2_colisiones_20261127.

### Comprobacion de la etapa 2

Se comprobaron 141 posiciones de recorrido usando la colision y la actualizacion
reales de Negan en el motor. Las rutas llegaron al interior de ambas estructuras.
Tambien se detectaron 21 paredes de la casa al colocar el cuerpo contra ellas.
La cantidad de objetos permanecio igual: no desaparecieron los pisos al pisarlos.
La compilacion Debug/x64 y el arranque bajo depuracion pasaron sin fallos de acceso a memoria.


## Etapa 3: zombis animados, vida y combate

Guia paso a paso: [Tutoriales/03_Zombis_y_combate.md](Tutoriales/03_Zombis_y_combate.md).

- F: golpe provisional de Negan. Mirar al zombi y acercarse; un golpe lo mata.
- R: reiniciar vida y encuentro. Los zombis quitan 10 de vida por ataque acertado.
- Animaciones Caminar, Atacar y Morir separadas de ANiM zombis.fbx y adaptadas al zombi original.
- Runtime: models/mojo/zombi_animado.glb. Fuente editable: Arte/Zombi/zombi_preparado.blend.
- Vida en Juego/Jugador.h; comportamiento en Juego/Enemigo.h/.cpp; paredes en Juego/Combate.h/.cpp.
- Negan conserva su modelo y todavia no tiene nuevas animaciones.
- 19 comprobaciones de combate/animacion correctas; arranque Debug/x64 sin infracciones de acceso.
- Rendimiento observado tras cargar: 117-151 FPS con dos zombis. No se redujeron sus triangulos.
- Respaldo: respaldo_etapa3_combate_20261127.


## Etapa 4: mano en primera persona, armas y recoleccion

Guia: [Tutoriales/04_Mano_armas_y_recoleccion.md](Tutoriales/04_Mano_armas_y_recoleccion.md).

- Mano de bloques creada en C++, con balanceo al caminar y golpe de 0.45 segundos.
- F golpea; dano al contacto (0.18 segundos). P cambia de vista; la mano solo aparece en primera persona.
- E recoge un objeto cercano y delante del personaje, respetando paredes.
- 1 puno (25), 2 bate (50), 3 personaje Knuckles (100). Zombis con 100 de vida.
- Bate en X=3/Z=1; Knuckles en X=7/Z=2. Se equipan al recogerlos.
- Inventario de madera, piedra, metal, comida y seis huesos. No incluye aun crafteo, consumir comida ni invocar al jefe.
- R restaura vida, enemigos, inventario y objetos del suelo.
- Clases nuevas en Juego: Inventario, Recolectable, ManoPrimeraPersona.
- Pruebas opcionales: Pruebas/ValidarEquipo.h/.cpp (MOJO_VALIDAR_EQUIPO).
- Respaldo previo: respaldo_etapa4_mano_20261128. Los GLB originales no se modificaron.
