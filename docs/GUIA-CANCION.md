# Guía rápida: partes, canción, SIDES y SWITCH (YELL; desde la 1.2.0)

Las teclas se nombran como en la pantalla: F3 es la tecla de más a la izquierda (Fa) y G5 la última (Sol).
En la 1.1.0 no hay SIDES, y NAME, LOOP/SONG y SONG REC están una tecla más a la izquierda (C5, D5, E5).

## Partes

Una **parte** (A, B, C, D) es una foto completa de la música: los 6 instrumentos, sus notas y su automatización.
Cada proyecto tiene 4, y hay 8 proyectos. Con **SAVE** mantenido:

| Teclas | Qué hacen |
|---|---|
| F3 G3 A3 B3 | tocar A, B, C, D (en el compás siguiente; parado, al instante). Varias sin soltar SAVE: giran en ese orden |
| C4 D4 E4 F4 | guardar la música en A, B, C, D |
| G4 A4 B4 C5 | SIDE A, B, C, D: cambiar esa parte de lado |
| F#4 G#4 A#4 C#5 (negras) | SW A, B, C, D: la parte alterna sola entre sus dos lados (0.0.3) |
| D5 | NAME: cambiar el nombre (en USER o PROJECT) |
| E5 | LOOP / SONG: qué toca PLAY |
| F5 | SONG REC |
| G5 | ARRANGE |

## Los dos lados de una parte

- Al guardar sobre una parte, lo nuevo queda en el lado A y lo que había pasa a ser el lado B.
- SAVE + SIDE va de un lado al otro. Si la parte está sonando, el otro lado entra en el compás siguiente.
- Solo hay dos lados: guardar otra vez descarta el que no estabas usando.
- Guardar dos veces lo mismo no cambia nada.
- En SAVE > PROJECT (3/6), "A B" indica que la parte tiene lado B; el recuadro marca el que está puesto.

## Los dos lados de un instrumento

- **EDIT** mantenido + **A3** (SIDE) cambia la toma del instrumento elegido: sus notas, su largo, su división y su
  automatización. El sonido y la mezcla son los mismos en los dos.
- La primera vez el lado B está vacío: grabá ahí. Otra vez EDIT + A3, y vuelve el A.
- Las dos tomas se guardan con la parte.
- (1.4.1) La tecla dice adónde vas a ir: en el lado A dice SIDE: B, y en el B dice SIDE: A. En gris claro, esa toma
  está vacía; con el gris del resto del teclado, tiene notas.

## Alternar solo entre A y B (SWITCH, desde la 0.0.3)

- **Una parte:** SAVE mantenido + la tecla **negra** de esa parte (F#4 = A, G#4 = B, A#4 = C, C#5 = D; en la pantalla
  dicen SW A..SW D). Mientras la parte suena en LOOP, cambia de lado cada vuelta: una vuelta el lado A, la siguiente
  el B (o con otra proporción, ver abajo). Una vuelta dura lo que el patrón más largo de la parte (16 pasos de 1/16 = 1 compás; 64 pasos = 4 compases).
  El cambio entra justo en el compás, como SAVE + SIDE. Otra vez la misma tecla, se apaga y se queda en el lado donde
  esté (con las proporciones, la tecla recorre todas y después apaga). Solo se puede prender en una parte que tiene lado B (si no, la tecla está apagada y avisa NO SIDE B YET).
- **Un instrumento:** EDIT mantenido + **B3** (SWITCH A/B; la tecla al lado de SIDE). El instrumento elegido cambia de
  toma cada vez que termina su patrón: arranca la otra desde el paso 1, con su propio largo. La tecla se enciende
  mientras está prendido. Si la otra toma está vacía, avisa OTHER SIDE EMPTY: queda una vuelta sí y una vuelta no.
- **Proporciones (desde la 0.0.6):** cada toque más de la misma tecla elige otra proporción, como el EVERY de los
  pasos. La pantalla dice cuál quedó (por ejemplo `T1: SWITCH 3A 1B`):

  | Toques | Proporción | Suena |
  |---|---|---|
  | 1 | 1A 1B | A B A B … (como antes) |
  | 2 | 2A 1B | A A B |
  | 3 | 3A 1B | A A A B: B una vez cada 3 A |
  | 4 | 4A 1B | A A A A B |
  | 5 | 7A 1B | siete A y una B (B cada 8 vueltas) |
  | 6 | 1A 2B | A B B |
  | 7 | 1A 3B | A B B B |
  | 8 | 2A 2B | A A B B |
  | 9 | apagado | |

  Si cambiás de lado a mano mientras está prendido, la cuenta sigue desde el lado donde quedó.
- Se pueden prender varios a la vez (partes e instrumentos).
- No funcionan mientras suena una canción (SONG) ni una cadena de partes.
- No se guardan: al apagar el FM-1 vuelven a estar apagados.
- Si guardás la parte mientras suena con SW prendido, el cambio no se puede hacer (STOP TO CHANGE SIDE) y SW se apaga.

## Armar la canción

La canción es una lista de hasta 16 filas: una parte y cuántos compases dura. Toca lo *guardado* en cada parte.

**Tocándola (SONG REC):** SAVE + F5, PLAY, y lanzá las partes con SAVE + F3..B3. Al dar STOP quedan escritas como
filas. Reemplaza la canción anterior.

**A mano (ARRANGE):** SAVE + G5.

| Control | Qué hace |
|---|---|
| Perilla 1 | la fila (al final, ADD y END) |
| Perilla 2 | la parte; a la izquierda de A, borrar la fila |
| Perilla 3 | los compases, 1 a 64 |
| Perilla 4 | la escena: a la derecha guarda los mutes, los macros y los efectos de ese momento; a la izquierda la borra |
| OCT+ | agregar una fila |
| Fila END, perilla 2 | STOP, x2 a x8 o LOOP |

**Escucharla:** en ARRANGE, PLAY toca la canción. Desde otra pantalla, SAVE + E5 elige LOOP (lo que estás editando) o
SONG. Mientras suena no se puede editar, y al terminar vuelve la música que tenías antes.
