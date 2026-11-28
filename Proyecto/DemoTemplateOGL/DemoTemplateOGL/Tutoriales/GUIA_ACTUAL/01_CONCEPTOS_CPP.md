# 01. El C++ que necesitas para leer este proyecto

[Volver al índice](00_INICIO.md)

## Variables y tipos

Una variable guarda un dato. `int vida = 100;` guarda un número entero. `float velocidad = 3.2f;` admite decimales. `bool construida = false;` guarda una respuesta de sí o no. El sufijo `f` indica que el literal decimal es de tipo `float`.

`glm::vec3` agrupa X, Y y Z. Aquí **Y es altura**; X y Z sirven para localizar cosas sobre el terreno. `glm::vec2` se utiliza muchas veces como pareja X/Z: su segundo componente se llama `.y` por ser un vector de dos componentes, aunque en esas listas represente Z del mundo.

## Funciones

Una función recibe datos y realiza una tarea. Por ejemplo, [Jugador.h](../../Juego/Jugador.h) contiene `recibirDanio(int cantidad)`. Al llamar `jugador.recibirDanio(10)` se le indica qué cantidad debe restar.

```cpp
void recibirDanio(int cantidad) {
    if (cantidad > 0) vida = (std::max)(0, vida - cantidad);
}
```

`void` significa que no devuelve un resultado. `std::max` elige el mayor de los dos valores: por eso la vida no baja de cero. Los paréntesis en `(std::max)` evitan un conflicto con una macro de Windows.

Un `if` es una condición: «si sucede esto, ejecuta aquello». `return` termina la función; puede devolver una respuesta si la función no es `void`.

## Clases, objetos y archivos

Una clase agrupa datos y acciones. `Jugador` define vida e inventario; `jugador` es el objeto concreto que guarda esos valores durante la partida.

El archivo `.h` presenta qué contiene la clase y qué funciones puedes usar. El `.cpp` explica cómo funcionan. Algunas clases pequeñas, como Inventario, contienen la implementación completa dentro del `.h`; no necesitan obligatoriamente un `.cpp`.

`public` permite usar un miembro desde fuera. `private` reserva los detalles internos a la clase. En vez de cambiar la vida desde cualquier sitio, llamamos `recibirDanio()` o `curar()`. Esto es **encapsulamiento**.

## Opciones con nombre

`enum class Arma { Puno, Bate, Knuckles };` define tres opciones. Es más fácil entender `Arma::Bate` que encontrar un `1` sin explicación. No significa que existan tres armas equipadas simultáneamente: el inventario guarda una opción actual.

## Punteros y referencias

`Model*` guarda la dirección de un modelo; no es otra copia de su geometría. `modelo->setActive(false)` utiliza ese puntero para ocultarlo. `&jugador` obtiene la dirección de un objeto.

En un parámetro como `Jugador& jugador`, `&` indica una referencia: la función trabaja con el jugador existente. Modificar su vida afecta a la partida real.

`new Model(...)` crea un objeto que seguirá existiendo al terminar la función. Su propietario debe eliminarlo después con `delete`. En este proyecto, `Scenario::ourModel` se encarga de los modelos del mundo. El vector `enemigos` solo conserva referencias a los mismos zombis: no debe borrarlos otra vez.

## Colecciones

`std::vector<Enemigo*> enemigos` es una lista de direcciones de enemigos. El bucle `for (Enemigo* enemigo : enemigos)` los recorre uno por uno. `push_back()` agrega un elemento.

Una `std::array` tiene un tamaño fijo. Inventario utiliza una para guardar cantidades por tipo de recurso.

## POO dentro del juego

- **Abstracción:** `inventario.gastar(...)` expresa la acción sin obligarte a manipular su arreglo interno.
- **Encapsulamiento:** vida, esperas y arma equipada se controlan mediante funciones.
- **Herencia:** `Enemigo : public Model` aprovecha la carga y el dibujo que ya ofrece Model.
- **Polimorfismo:** Lluvia y Estructura utilizan comportamientos de Model, y clases como Lluvia redefinen `Draw()` para dibujarse de otra manera.

También hay **composición**: Jugador contiene un Inventario; Partida contiene un Clima. No todo tiene que heredar de Model. Las reglas que no necesitan geometría pueden ser clases normales.

Para comprobar que entendiste: explica con tus palabras por qué `Enemigo*` y `new Enemigo(...)` no son lo mismo, y por qué no debemos hacer `delete` dos veces sobre un zombi.
